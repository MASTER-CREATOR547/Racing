# NEON RUN — Native Circuit

A native C++ 3D racing prototype built with [raylib 5.5](https://www.raylib.com/) and CMake.

## Current build

- Third-person 3D camera that follows the player
- Player car with gradual steering response
- Acceleration, coasting, and braking
- Five rival cars with simple lane movement
- Sparse trackside traffic cones and barriers
- Speed display and FPS counter

This is an early playable prototype, not a finished photorealistic racing simulator. The cars and track are currently made from simple 3D shapes.

## Controls

| Key | Action |
| --- | --- |
| W / Up | Accelerate |
| S / Down | Brake |
| A / Left | Steer left |
| D / Right | Steer right |
| Esc | Quit |

## Build

You need:
- A C++17 compiler
- CMake 3.20+
- Git
- The platform's normal C/C++ build tools

CMake downloads raylib 5.5 automatically during the first configure, so an internet connection is required for that step.

### macOS / Linux

```bash
cmake -S . -B build
cmake --build build --config Release
./build/neon-run
```

### Windows

Open a terminal in this repository:

```powershell
cmake -S . -B build
cmake --build build --config Release
.\build\Release\neon-run.exe
```

If your generator places the executable directly in `build`, run that copy instead.

## Project structure

```
neon-run/
├── CMakeLists.txt
├── README.md
├── .gitignore
└── src/
    └── main.cpp
```

## Next development targets

- Continuous track scrolling and lap system
- Improved car models, materials, lighting, and shadows
- Collision response for cones and rival cars
- Race positions, checkpoints, and finish line
- More advanced vehicle handling and audio
