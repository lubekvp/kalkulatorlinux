CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17
LDFLAGS = -lfltk

calculator: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o calculator $(LDFLAGS)

run: calculator
	./calculator

clean:
	rm -f calculator
