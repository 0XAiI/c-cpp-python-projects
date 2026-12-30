# My Chess

A simple chess game written in C using SDL2 for graphics, text, and sound support.

## Build Instructions

```bash
mkdir build && cd build
cmake ..
make
```

The executable `my_chess` will be created in the build directory.

## Running

```bash
./my_chess
```

Assets (fonts, piece images, sounds) are copied from the `assets/` directory to the output directory automatically during build.

## Project Structure

- `src/` - C source files (.c)
- `include/` - Header files (.h)
- `assets/` - Fonts, piece images, and sound files
- `CMakeLists.txt` - Build configuration using CMake and SDL2 dependencies

## Controls

- Use mouse to select and move pieces
- Press `ESC` or `Q` to quit
- Additional controls may be available in the game menu

## Dependencies

- SDL2
- SDL2_image
- SDL2_ttf
- SDL2_mixer

These can be installed via your package manager (e.g., `apt install libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev` on Debian/Ubuntu).