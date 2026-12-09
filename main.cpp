
#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Window.H>

#include <iomanip>
#include <sstream>
#include <string>

using namespace std;

Fl_Box* expressionBox; // Small text at the top (example: "12 +")
Fl_Box* displayBox;    // Big main number display (example: "5")

string currentInput = "0"; 
string expressionText = "";
double firstNumber = 0.0;   
string currentOp = "";      
bool startNewNumber = true; 
bool hasError = false;     

string formatNumber(double number) {
    if (number == 0.0) {
        number = 0.0;
    }
    ostringstream out;
    out << setprecision(12) << number;
    return out.str();
}


void updateDisplay() {
    expressionBox->copy_label(expressionText.c_str());
    displayBox->copy_label(currentInput.c_str());

    
    if (hasError) {
        displayBox->labelsize(20);
    } else if (currentInput.length() > 11) {
        displayBox->labelsize(24);
    } else if (currentInput.length() > 8) {
        displayBox->labelsize(30);
    } else {
        displayBox->labelsize(38);
    }

    expressionBox->redraw();
    displayBox->redraw();
}


void resetCalculator() {
    currentInput = "0";
    expressionText = "";
    firstNumber = 0.0;
    currentOp = "";
    startNewNumber = true;
    hasError = false;
    updateDisplay();
}

// Perform the math between a and b; returns false if dividing by zero
bool calculate(double a, double b, const string& op, double& result) {
    if (op == "+") {
        result = a + b;
    } else if (op == "-") {
        result = a - b;
    } else if (op == "×") {
        result = a * b;
    } else if (op == "÷") {
        if (b == 0.0) {
            return false;
        }
        result = a / b;
    } else {
        result = b;
    }
    return true;
}


void onNumberClick(Fl_Widget* widget, void*) {
    string digit = widget->label();

    if (hasError) {
        resetCalculator();
    }

    // If we just finished a calculation with "=", clear the old expression
    if (currentOp.empty() && startNewNumber) {
        expressionText = "";
    }

    if (startNewNumber) {
        if (digit == ".") {
            currentInput = "0.";
        } else {
            currentInput = digit;
        }
        startNewNumber = false;
    } else {
       
        if (digit == "." && currentInput.find('.') != string::npos) {
            return;
        }

        if (currentInput.length() >= 15) {
            return;
        }
        // Replace a single leading "0" with the new digit (unless it's ".")
        if (currentInput == "0" && digit != ".") {
            currentInput = digit;
        } else {
            currentInput += digit;
        }
    }

    updateDisplay();
}


void onOperatorClick(Fl_Widget* widget, void*) {
    string op = widget->label();

    if (hasError) {
        resetCalculator();
    }

    
    if (!currentOp.empty() && !startNewNumber) {
        double secondNumber = stod(currentInput);
        double result = 0.0;

        if (!calculate(firstNumber, secondNumber, currentOp, result)) {
            hasError = true;
            currentInput = "Cannot divide by zero";
            expressionText = "";
            currentOp = "";
            startNewNumber = true;
            updateDisplay();
            return;
        }

        firstNumber = result;
        currentInput = formatNumber(result);
    } else {
        firstNumber = stod(currentInput);
    }

    currentOp = op;
    expressionText = formatNumber(firstNumber) + " " + currentOp;
    startNewNumber = true;
    updateDisplay();
}

void onEqualsClick(Fl_Widget*, void*) {
    if (hasError) {
        resetCalculator();
        return;
    }

    if (currentOp.empty()) {
        return;
    }

    double secondNumber = stod(currentInput);
    double result = 0.0;

    expressionText =
        formatNumber(firstNumber) + " " + currentOp + " " + formatNumber(secondNumber) + " =";

    if (!calculate(firstNumber, secondNumber, currentOp, result)) {
        hasError = true;
        currentInput = "Cannot divide by zero";
        currentOp = "";
        startNewNumber = true;
        updateDisplay();
        return;
    }

    currentInput = formatNumber(result);
    firstNumber = result;
    currentOp = "";
    startNewNumber = true;
    updateDisplay();
}

// Called when "C" is clicked
void onClearClick(Fl_Widget*, void*) {
    resetCalculator();
}

// Called when "<-" (backspace) is clicked
void onBackspaceClick(Fl_Widget*, void*) {
    if (hasError) {
        resetCalculator();
        return;
    }

    if (startNewNumber) {
        return;
    }

    if (currentInput.length() > 1) {
        currentInput.pop_back();
        if (currentInput == "-") {
            currentInput = "0";
            startNewNumber = true;
        }
    } else {
        currentInput = "0";
        startNewNumber = true;
    }

    updateDisplay();
}

// Helper function to create styled buttons without repeating code
Fl_Button* makeButton(
    int x,
    int y,
    int w,
    int h,
    const char* label,
    Fl_Color bgColor,
    Fl_Color pressColor,
    Fl_Color textColor,
    Fl_Callback* callback
) {
    Fl_Button* btn = new Fl_Button(x, y, w, h, label);
    btn->box(FL_THIN_UP_BOX);
    btn->color(bgColor);
    btn->selection_color(pressColor);
    btn->labelcolor(textColor);
    btn->labelfont(FL_HELVETICA_BOLD);
    btn->labelsize(20);
    btn->clear_visible_focus();
    btn->callback(callback);
    return btn;
}

int main(int argc, char** argv) {
    // Window size and layout constants
    const int padding = 10;
    const int gap = 6;
    const int btnW = 72;
    const int btnH = 58;
    const int cols = 4;
    const int rows = 5;

    const int displayY = 12;
    const int exprH = 26;
    const int mainDispH = 62;
    const int gridStartY = displayY + exprH + mainDispH + 14;

    const int winW = padding * 2 + cols * btnW + (cols - 1) * gap;
    const int winH = gridStartY + rows * btnH + (rows - 1) * gap + padding;

   
    Fl_Color windowBg = fl_rgb_color(243, 243, 243);
    Fl_Color numBg = fl_rgb_color(255, 255, 255);
    Fl_Color numPress = fl_rgb_color(235, 235, 235);
    Fl_Color opBg = fl_rgb_color(249, 249, 249);
    Fl_Color opPress = fl_rgb_color(228, 228, 228);
    Fl_Color eqBg = fl_rgb_color(0, 103, 192);
    Fl_Color eqPress = fl_rgb_color(0, 84, 158);
    Fl_Color darkText = fl_rgb_color(25, 25, 25);
    Fl_Color mutedText = fl_rgb_color(100, 100, 100);

    // Create the main window
    Fl_Window* window = new Fl_Window(winW, winH, "Calculator");
    window->color(windowBg);

    // Top small expression display
    expressionBox = new Fl_Box(padding, displayY, winW - padding * 2, exprH, "");
    expressionBox->box(FL_FLAT_BOX);
    expressionBox->color(windowBg);
    expressionBox->align(FL_ALIGN_RIGHT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);
    expressionBox->labelfont(FL_HELVETICA);
    expressionBox->labelsize(15);
    expressionBox->labelcolor(mutedText);

    // Main big number display
    displayBox = new Fl_Box(padding, displayY + exprH, winW - padding * 2, mainDispH, "0");
    displayBox->box(FL_FLAT_BOX);
    displayBox->color(windowBg);
    displayBox->align(FL_ALIGN_RIGHT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);
    displayBox->labelfont(FL_HELVETICA_BOLD);
    displayBox->labelsize(38);
    displayBox->labelcolor(darkText);

    const int wideBtnW = btnW * 2 + gap; // 2-column button width

    // X positions for each column and Y positions for each row
    const int x0 = padding + 0 * (btnW + gap);
    const int x1 = padding + 1 * (btnW + gap);
    const int x2 = padding + 2 * (btnW + gap);
    const int x3 = padding + 3 * (btnW + gap);

    const int y0 = gridStartY + 0 * (btnH + gap);
    const int y1 = gridStartY + 1 * (btnH + gap);
    const int y2 = gridStartY + 2 * (btnH + gap);
    const int y3 = gridStartY + 3 * (btnH + gap);
    const int y4 = gridStartY + 4 * (btnH + gap);

    // Row 0: [  C  ] [ <- ] [ ÷ ]
    makeButton(x0, y0, wideBtnW, btnH, "C", opBg, opPress, darkText, onClearClick);
    makeButton(x2, y0, btnW, btnH, "<-", opBg, opPress, darkText, onBackspaceClick);
    makeButton(x3, y0, btnW, btnH, "÷", opBg, opPress, darkText, onOperatorClick);

    // Row 1: [ 7 ] [ 8 ] [ 9 ] [ × ]
    makeButton(x0, y1, btnW, btnH, "7", numBg, numPress, darkText, onNumberClick);
    makeButton(x1, y1, btnW, btnH, "8", numBg, numPress, darkText, onNumberClick);
    makeButton(x2, y1, btnW, btnH, "9", numBg, numPress, darkText, onNumberClick);
    makeButton(x3, y1, btnW, btnH, "×", opBg, opPress, darkText, onOperatorClick);

    // Row 2: [ 4 ] [ 5 ] [ 6 ] [ - ]
    makeButton(x0, y2, btnW, btnH, "4", numBg, numPress, darkText, onNumberClick);
    makeButton(x1, y2, btnW, btnH, "5", numBg, numPress, darkText, onNumberClick);
    makeButton(x2, y2, btnW, btnH, "6", numBg, numPress, darkText, onNumberClick);
    makeButton(x3, y2, btnW, btnH, "-", opBg, opPress, darkText, onOperatorClick);

    // Row 3: [ 1 ] [ 2 ] [ 3 ] [ + ]
    makeButton(x0, y3, btnW, btnH, "1", numBg, numPress, darkText, onNumberClick);
    makeButton(x1, y3, btnW, btnH, "2", numBg, numPress, darkText, onNumberClick);
    makeButton(x2, y3, btnW, btnH, "3", numBg, numPress, darkText, onNumberClick);
    makeButton(x3, y3, btnW, btnH, "+", opBg, opPress, darkText, onOperatorClick);

    // Row 4: [  0  ] [ . ] [ = ]
    makeButton(x0, y4, wideBtnW, btnH, "0", numBg, numPress, darkText, onNumberClick);
    makeButton(x2, y4, btnW, btnH, ".", numBg, numPress, darkText, onNumberClick);
    makeButton(x3, y4, btnW, btnH, "=", eqBg, eqPress, FL_WHITE, onEqualsClick);

    window->end();
    window->show(argc, argv);

    return Fl::run();
}
