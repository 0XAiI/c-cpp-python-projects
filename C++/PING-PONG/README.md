# PING-PONG

A Pong game with an AI opponent, built with SDL2.

## Features

- Control the left paddle with W/S.
- AI-controlled right paddle that follows the ball.
- Ball physics with sound effects.
- Saves the last match scores to `data/data.txt`.

## Requirements

- CMake and a C++17 compiler
- SDL2, SDL2_image, and SDL2_ttf
- miniaudio header

## Build

```bash
cmake -B build -S .
cmake --build build
```

## Run

Run from the project folder so `data/`, `img/`, `font/`, and `sound/` can be found:

```bash
./build/PingPong
```
