# GameEngine

A minimal Qt 6 C++ game-engine window whose content is rendered with OpenGL. The
`GameEngineView` draws a colored 2D triangle using an OpenGL 3.3 core-profile
shader; there are no Qt-painted controls over the render area.
Hold the left and right arrow keys to rotate the triangle counter-clockwise and
clockwise, respectively.

## Build and run (Windows)

Requires Qt 6.2 or newer with the Widgets, OpenGL, and OpenGLWidgets components,
plus CMake 3.16 or newer and a C++17 compiler.

```powershell
cmake -S . -B build
cmake --build build
.\build\Debug\GameEngine.exe
```

For a single-configuration generator, the executable is typically at
`.\build\GameEngine.exe`.

## macOS

### Install prerequisites

If the Xcode Command Line Tools are not already installed, install them to get
Apple Clang, the linker, and the macOS SDK:

```sh
xcode-select --install
```

Install [Homebrew](https://brew.sh/) if it is not already installed, then install
CMake and Qt 6:

```sh
brew update
brew install cmake qt
brew install --cask visual-studio-code
```

The Homebrew `qt` formula supplies the Qt modules this project needs
(`Widgets`, `OpenGL`, and `OpenGLWidgets`). No separate OpenGL package is
required; OpenGL is provided by macOS. Apple has deprecated OpenGL, so the Mac
must support the OpenGL 3.3 core-profile context requested by the application.

### VS Code

Install VS Code, then install these extensions from the Extensions view:

- **CMake Tools** (`ms-vscode.cmake-tools`) - configure and build the CMake
  project.
- **C/C++** (`ms-vscode.cpptools`) - C++ language support and debugging.

Open the project folder in VS Code. In the Command Palette, run **CMake: Select
a Kit** and choose the Apple Clang kit provided by the Xcode Command Line Tools.
Then run **CMake: Configure** and **CMake: Build**. The Windows-specific VS Code
settings described below are local and are not needed on macOS.

### Build and run

From the project root, configure with the Qt installation provided by Homebrew,
build, and launch the executable:

```sh
cmake -S . -B build \
  -DCMAKE_BUILD_TYPE=Debug \
  -DQt6_DIR="$(brew --prefix qt)/lib/cmake/Qt6"
cmake --build build
./build/GameEngine
```

These commands also work in VS Code's integrated terminal. If CMake cannot find
Qt, check that `brew --prefix qt` points to the Homebrew Qt installation and
that `Qt6_DIR` includes its `lib/cmake/Qt6` directory.

## VS Code

The recommended extensions are **CMake Tools** (`ms-vscode.cmake-tools`) and
**C/C++** (`ms-vscode.cpptools`). On Windows, the local workspace configuration
uses the MSVC 2026 x64 kit and a Debug build configuration; select
**GameEngine MSVC 2026 x64** with **CMake: Select a Kit**, then press **F5** to
build and debug the `GameEngine` target. This local configuration expects Qt at
`C:\Qt\6.10.3\msvc2022_64`; if your installation differs, update `Qt6_DIR` in
`.vscode/settings.json` and the Qt `bin` path in `.vscode/launch.json`. These
machine-specific VS Code files are not included in the repository.

The triangle is drawn entirely by the OpenGL context and serves as the engine's
first render pass.
