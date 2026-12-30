# Paint

A small drawing program built with SDL2.

## Features

- Draw with a circular brush using the left mouse button.
- Change brush size with the Up/Down arrow keys.
- Choose from 9 colors.
- Press S to save a PNG to `saves/`.
- Press Enter to clear the canvas; Esc or Q to quit.

## Requirements

- CMake and a C++17 compiler
- SDL2 and SDL2_image

## Build

```bash
cmake -B build -S .
cmake --build build
```

## Run

Run from the project folder so `icon/` and `saves/` can be found:

```bash
./build/Paint
```
