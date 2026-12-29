# Asciidynamics

A ASCII liquid simulation that runs on the terminal, implemented in C++
![Asciidynamics](screenshots/asciidynamics.png)

## Requirements

* [CMake 3.20+](https://cmake.org)

# Getting Started

### Command line arguments

* `--file=` to choose the text file that you want to liquefy (This option must be set)
* `-w=` to set the width of the viewport; 0 sets it to terminal width; default is 60 (e.g. -w=80)
* `-h=` to set the height of the viewport; 0 sets it to terminal height; default is 30 (e.g. -h=40)
* `-fps=` to set the target FPS of the application; 0 removes FPS cap; default is 30 (e.g. -fps=60)
* `-brd=` (y/n) to enable/disable borders; default is on (e.g. -brd=n)

## Building

1. Clone the repository using `git clone --recursive https://github.com/VergilSparda114514/asciidynamics.git`
2. Run `cmake` to generate Makefiles
3. Run `make` to build the project

### 3rd party libraries

* [FTXUI](https://github.com/ArthurSonzogni/FTXUI)
* [glm](https://github.com/g-truc/glm)

