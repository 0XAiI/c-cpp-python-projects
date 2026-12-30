# ImageViewer

A simple image viewer built with SDL2 and stb_image.

## Features

- Supports JPG, PNG, TGA, BMP, PSD, GIF, HDR, and PIC images.
- Opens `images/example0.png` at startup.
- Smooth scaling with linear texture filtering.
- Close with Esc, Q, or the window button.

## Requirements

- C compiler (`clang`) and `make`
- SDL2
- SDL2_image
- `stb_image.h` is included in the project

## Build

```bash
make
```

## Run

```bash
./main
```
