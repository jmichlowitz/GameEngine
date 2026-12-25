# GameEngine

A small C++17 game engine library built on SFML 3's Graphics module. It
contains no game and no program entry point.

The library provides:

- `Window` for the SFML window, events, and generic device input snapshots.
- `Renderer` for starting and ending frames, drawing, updating the view on resize, and reading the window size.
- `Input` for generic keyboard state with no game-specific fields.
- `CollisionDetector` for AABB, circle, convex-polygon, and circle/polygon
  overlap tests. Collision results include an A-to-B normal, penetration
  depth, and a minimum translation vector for moving B out of the overlap.
- `IGame` as the interface for game input, update, and rendering.
- `Application` for the main loop.

A game links the `engine` target and supplies an `IGame` implementation. The
game target receives the engine headers and SFML through the `engine` target.

Polygon tests expect convex vertices in perimeter order and return no
collision when fewer than three vertices are supplied. Touching shapes are
not considered overlapping. When a collision is reported, adding
`CollisionResult::getMTV()` to shape B's position resolves the overlap.

## Requirements

- CMake 3.28 or newer.
- A C++17 compiler:
  - **Windows:** Visual Studio 2022 or newer with the **Desktop development
    with C++** workload and a Windows SDK.
  - **macOS:** Xcode Command Line Tools.
- SFML 3's Graphics module.
- Git and vcpkg for the Windows dependency setup below.

## Build the engine

### Windows

Use vcpkg with the project manifest. From a Visual Studio Developer terminal:

```powershell
$env:VCPKG_ROOT = "$env:USERPROFILE\vcpkg"
git clone https://github.com/microsoft/vcpkg.git "$env:VCPKG_ROOT"
& "$env:VCPKG_ROOT\bootstrap-vcpkg.bat"
cmake -S . -B build `
  -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT\scripts\buildsystems\vcpkg.cmake" `
  -DVCPKG_TARGET_TRIPLET=x64-windows
cmake --build build --config Release
```

The first configure downloads and builds SFML and may take a few minutes. Skip
the clone and bootstrap commands if vcpkg is already installed. Set
`VCPKG_ROOT` to that installation.

### macOS

```sh
xcode-select --install
brew update
brew install cmake sfml
cmake -S . -B build \
  -DCMAKE_PREFIX_PATH="$(brew --prefix sfml)"
cmake --build build
```

## Use the engine in a game

The `SampleGame` repository is an example game. It fetches this repository
with CMake `FetchContent` and links the `engine` target. Other games can do the
same, or link an installed build of the library.
