# Asteroids

A small Asteroids-style arcade game written in C++17 with [raylib](https://www.raylib.com/).

> **Status:** early work in progress. Right now you can fly a ship around the screen. Asteroids, shooting, collisions, and scoring are still to come.

## Controls

| Action        | Keys                  |
|---------------|-----------------------|
| Rotate left   | `A` / `←`             |
| Rotate right  | `D` / `→`             |
| Thrust        | `W` / `↑`             |
| Quit          | `Esc` or close window |

## Requirements

- **Visual Studio 2022 or newer** with the **Desktop development with C++** workload.
  Make sure **C++ CMake tools for Windows** is selected; it's on by default and includes CMake and Ninja.
- An internet connection for the first configure, when CMake downloads raylib.

You don't need to install raylib yourself. CMake fetches and builds it automatically with `FetchContent`, using the version pinned in [CMakeLists.txt](CMakeLists.txt).

## Building and running

### In Visual Studio

1. **File → Open → Folder…** and choose this repository's root folder. Don't create a solution; Visual Studio reads `CMakeLists.txt` directly.
2. Wait for CMake to finish configuring. The first run takes a little while because it downloads and builds raylib. Watch the **Output → CMake** pane.
3. In the toolbar's configuration dropdown, pick **x64 Debug** or **x64 Release**. These come from [CMakePresets.json](CMakePresets.json).
4. In the startup item dropdown, choose **asteroids.exe**.
5. Press **F5** to build and debug, or **Ctrl+F5** to run without the debugger.

Build output goes to `out/build/<preset>/`, which is git-ignored.

If CMake gets into a bad state, use **Project → Delete Cache and Reconfigure**.

### From the command line

Run these from a **Developer PowerShell / Command Prompt for VS**, so that `cl.exe` and Ninja are on your `PATH`:

```powershell
cmake --preset x64-debug
cmake --build --preset x64-debug
.\out\build\x64-debug\asteroids.exe
```

Use `x64-release` for an optimized build.

On Linux and macOS, use the `debug` and `release` presets instead. Any C/C++ compiler works, as long as raylib's system dependencies are installed (on Linux: the X11/OpenGL development packages).

## Project layout

```
.
├── CMakeLists.txt     # Build definition; fetches raylib, builds the `asteroids` target
├── CMakePresets.json  # Shared Debug/Release configurations (VS + command line)
├── src/
│   ├── main.cpp     # Window setup and main game loop
│   ├── Ship.h       # Player ship type
│   └── Ship.cpp
└── assets/          # (planned) textures/sounds, copied next to the exe at build time
```

Source files are listed explicitly in `add_executable` in `CMakeLists.txt`. Visual Studio's **Add → New File** in the CMake Targets view adds them there for you. If you create a file another way, add it to the list yourself.

## Build notes

- **Release builds** on Windows are linked as GUI applications, so no console window opens. **Debug builds** keep the console, which makes `printf`/`std::cout` debugging easy.
- **raylib** (5.5) is downloaded as a release tarball with a pinned SHA-256. To upgrade it, change the URL and `URL_HASH` in `CMakeLists.txt` and reconfigure.
- Our code builds with `/W4` (MSVC) or `-Wall -Wextra -Wpedantic` (GCC/Clang). These flags don't apply to raylib.
