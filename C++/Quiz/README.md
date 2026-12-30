# Quiz

A multiple-choice quiz game with Undertale-inspired visuals, built with Raylib.

## Features

- 10 questions across geography, math, science, and literature.
- Move a heart character with the arrow keys to pick an answer.
- 60-second timer per run.
- Final score ranked from S to D.
- Background music and retro pixel fonts.

## Requirements

- CMake and a C++17 compiler
- Raylib

## Build

```bash
cmake -B build -S .
cmake --build build
```

## Run

Run from the project folder so `font/`, `img/`, and `music/` can be found:

```bash
./build/Quiz
```
