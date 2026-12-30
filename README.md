# Raylib Tetris

A classic Tetris clone built from scratch in C++ using [raylib](https://www.raylib.com/) and CMake.

## Features
- Classic Tetris grid and tetromino block mechanics
- Line-clearing and piece-rotation sound effects
- Background music
- Custom font styling

## Project Structure
- `main.cpp` – Entry point and game loop
- `game.h` / `game.cpp` – Core game state and rules
- `Grid.h` / `Grid.cpp` – Board grid logic and line clearing
- `block.h` / `block.cpp` – Tetromino block definitions and movement
- `colors.h` / `colors.cpp` – Color palette
- `position.h` / `position.cpp` – Grid coordinate helpers
- `Assets/` – Font (`ChakraPetch-Bold.ttf`), audio (`music.mp3`, `clear.mp3`, `rotate.mp3`), and icon (`tetrico.ico`)
- `CMakeLists.txt` – Build configuration

## Controls
- **Left / Right Arrow:** Move piece
- **Down Arrow:** Soft drop
- **Up Arrow:** Rotate piece

## Building from Source
### Prerequisites
- C++ compiler (GCC/MinGW, Clang, or MSVC)
- [CMake](https://cmake.org/)
- [raylib](https://www.raylib.com/)

### Build Steps
```bash
git clone <your-repo-url>
cd RaylibTetris
cmake -B build
cmake --build build