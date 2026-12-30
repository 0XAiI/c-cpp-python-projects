# QrCode

A terminal tool that generates a QR code from text and saves it as a PNG image.

## Features

- Enter text and choose a QR mask pattern from 0 to 7.
- Generates the QR code with the bundled qrcodegen library.
- Writes the image to `output.png` using TinyPngOut.

## Requirements

- C compiler (`clang`) and `make`
- libcs50
- qrcodegen and TinyPngOut are included in the project

## Build

```bash
make
```

## Run

```bash
./main
```

The generated image is saved as `output.png` in the project folder.
