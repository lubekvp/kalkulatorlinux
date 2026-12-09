# Simple Windows-Style Calculator (C++ & FLTK)

A beginner-friendly copy of the basic Windows Calculator for Linux, written in C++ using the **FLTK** GUI library.

## Features

- Windows-style light theme and button layout (`0–9`, `.`, `+`, `-`, `×`, `÷`, `C`, `<-`, `=`)
- Two-line display showing the current expression and main number
- Chained calculations (e.g., `2 + 3 + 4`)
- Division-by-zero protection (`Cannot divide by zero`)
- Single, well-commented source file (`main.cpp`)

## Install FLTK (Ubuntu / Debian)

```bash
sudo apt update
sudo apt install libfltk1.3-dev
```

## Build & Run

Using `g++` directly:

```bash
g++ -Wall -Wextra -std=c++17 main.cpp -o calculator -lfltk
./calculator
```

Or using `make`:

```bash
make run
```
