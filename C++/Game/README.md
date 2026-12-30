# Game

A space shooter built with Raylib.

## Features

- Move the spaceship with Left/Right and shoot with Space.
- Descending aliens in waves; each hit adds score.
- Collision with an alien ends the game.
- Laser and explosion sound effects.
- Saves the high score to `Score.txt`.

## Requirements

- CMake and a C++11 compiler
- Raylib

## Build

```bash
cmake -B build -S .
cmake --build build
```

## Run

Run from the project folder so `img/`, `font/`, `sound/`, and `Score.txt` can be found:

```bash
./build/Game
```
