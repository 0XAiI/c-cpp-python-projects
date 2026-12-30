# Pacman

A Pac-Man game built with C++20 and SFML.

## Features

- Tile-based map with pellets and power pellets.
- Move with the arrow keys or WASD.
- Four ghosts with different behaviors; they chase, scatter, and flee.
- Scoring, lives, and a menu screen.
- Sound effects and custom fonts.

## Requirements

- CMake 3.20+ and a C++20 compiler
- SFML

## Build

```bash
cmake -B build -S .
cmake --build build
```

## Run

Run from the project folder so the files in `assets/` can be loaded:

```bash
./build/Pacman
```
