# Snake++

Snake++ is a polished retro-inspired Snake game built in modern C++.  
It uses procedural visuals and synthesized audio to keep the whole project code-driven.

## Tech Stack

- C++20
- SDL3
- CMake

## Screenshot

![Snake++ screenshot](screenshot.png)

## Build

### Windows

```powershell
cmake -S . -B build
cmake --build build --config Debug
```

### Linux

```bash
cmake -S . -B build
cmake --build build
```

SDL3 can be installed locally or fetched automatically by CMake.

## Run

### Windows

```powershell
.\build\Debug\snakepp.exe
```

### Linux

```bash
./build/snakepp
```
