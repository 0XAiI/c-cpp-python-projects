# C, C++ and Python Projects

A collection of small games, tools, and utilities written in C, C++, and Python.

## Languages

- C
- C++
- Python

## Projects

### C
- [Chess](./C/Chess/) - Chess game with a graphical interface, piece movement, legal move validation, and sound effects.
- [Weather](./C/Weather/) - Current weather for Algerian cities using the OpenWeatherMap API.
- [TypeGame](./C/TypeGame/) - Typing speed and accuracy game with three difficulty levels.
- [Functions](./C/Functions/) - Function plotter for common math functions.
- [ImageViewer](./C/ImageViewer/) - Image viewer built with SDL2 and stb_image.
- [MatchGame](./C/MatchGame/) - Match-3 puzzle game built with Raylib.
- [QJG](./C/QJG/) - Quote and joke generator using public APIs.
- [QrCode](./C/QrCode/) - QR code generator that saves the result as a PNG file.
- [SnakeGame](./C/SnakeGame/) - Classic snake game built with Raylib.
- [Sudoku](./C/Sudoku/) - Sudoku puzzle generator and solver.
- [TaskManager](./C/TaskManager/) - Graphical to-do list built with Raylib.
- [Translator](./C/Translator/) - Text translation tool using libcurl.
- [Interpreter](./C/Interpreter/) - Simple arithmetic expression interpreter.
- [Download_YT_Links](./C/Download_YT_Links/) - YouTube video and audio downloader using yt-dlp, mpv, and ffmpeg.
- [OMORI](./C/OMORI/) - Small 2D exploration game inspired by OMORI.

### C++

- [PING-PONG](./C++/PING-PONG/) - Pong game with an AI opponent, built with SDL2.
- [Game](./C++/Game/) - Space shooter built with Raylib.
- [Paint](./C++/Paint/) - Simple drawing program built with SDL2.
- [Quiz](./C++/Quiz/) - Multiple-choice quiz game built with Raylib.
- [MPlayer](./C++/MPlayer/) - Music player with an audio visualizer, built with SFML.
- [Pacman](./C++/Pacman/) - Pac-Man game built with SFML.
- [Tetris](./C++/Tetris/) - Tetris game built with Raylib.

### Python

- [DigitRecognition](./Python/DigitRecognition/) - Handwritten digit recognition with TensorFlow/Keras.
- [AiChatBot](./Python/AiChatBot/) - Command-line chatbot using the Groq API.

## Building

Each project has its own README with the required dependencies, build commands, and run command.

C projects use Makefiles:

```bash
cd C/<Project>
make
```

C++ projects use CMake:

```bash
cd C++/<Project>
cmake -B build -S .
cmake --build build
```

Run the executable from the project folder so it can find its assets. The C++ dependencies are listed in [C++/vcpkg.json](./C++/vcpkg.json); you can install them with vcpkg or your system package manager. All C++ projects can also be built together from [C++/CMakeLists.txt](./C++/CMakeLists.txt).

Python projects are run from their project folders. See each project README for the install command.
