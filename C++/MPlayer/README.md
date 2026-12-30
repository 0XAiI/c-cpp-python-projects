# MPlayer

A music player with an audio visualizer, built with SFML.

## Features

- Pick a track from `~/Music` with fzf or enter a file path.
- Play MP3, WAV, FLAC, OGG, and MP4 files.
- Converts MP4 files to WAV with ffmpeg.
- Up/Down for volume, Left/Right for playback speed, M to mute, Space for play/pause, and Q/Esc to quit.
- Real-time audio visualizer bars.

## Requirements

- CMake and a C++17 compiler
- SFML 3
- ffmpeg (for MP4 files)
- fzf (optional, used on Linux to pick tracks)

## Build

```bash
cmake -B build -S .
cmake --build build
```

## Run

```bash
./build/MPlayer
```
