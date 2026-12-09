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
