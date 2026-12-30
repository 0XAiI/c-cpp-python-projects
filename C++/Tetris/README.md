# Tetris

A Tetris game built with C++17 and Raylib.

## Features

- All seven tetromino pieces on a 10×20 board.
- Move with the arrow keys, rotate with Up, hard drop with Space.
- Clear lines to score points; speed increases over time.
- Next-piece preview and a menu screen.
- Saves the high score to `data/highscores.txt`.
- Background music.

## Requirements

- CMake and a C++17 compiler
- Raylib

## Build

```bash
cmake -B build -S .
cmake --build build
```

## Run

Run from the project folder so the files in `resources/` and `data/` can be found:

```bash
./build/Tetris
```
