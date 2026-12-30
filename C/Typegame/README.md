# TypeGame

A typing speed and accuracy game with three difficulty levels.

## Features

- Easy, Medium, and Hard levels.
- Live feedback with correct letters in green and mistakes in red.
- Tracks accuracy, words per second, and wrong words.
- Saves results to `include/UserData.txt`.
- Ctrl+Backspace removes five characters at once.

## Requirements

- C compiler (`gcc`) and `make`
- Raylib

## Build

```bash
cd src
make
```

## Run

Run from the `src` folder so the font and data paths work:

```bash
cd src
./main
```

Or build and run in one step:

```bash
cd src
make run
```
