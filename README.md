# GameEngine

A minimal C++17 application using SFML 3 to open a 960-by-540 window and render
a colored triangle. Hold the left arrow key to rotate counter-clockwise or the
right arrow key to rotate clockwise. Holding both keys stops rotation. Rotation
pauses when the window is unfocused. The native window frame follows the OS
appearance using SFML's standard decorated window, with no platform-specific
theme API. Resizing keeps the triangle centered and scales it proportionally
to fit the window. The rendered canvas keeps its own colors.

## Requirements

- CMake 3.28 or newer (required by the SFML 3 release selected by the
  dependency configuration).
- A C++17 compiler:
  - **Windows:** Visual Studio 2022 or newer with the **Desktop development
    with C++** workload and a Windows SDK.
  - **macOS:** Xcode Command Line Tools.
- SFML 3's Graphics module. The project requires only the Graphics feature; its
  window and system dependencies are installed with it.
- Git for the Windows vcpkg setup below.

The project no longer depends on Qt.

## Windows setup

1. Install Visual Studio 2022 or newer and select the **Desktop development
   with C++** workload. Ensure the MSVC compiler, Windows SDK, and CMake tools
   are selected. Install [Visual Studio Code](https://code.visualstudio.com/)
   and [Git for Windows](https://git-scm.com/download/win) if they are not
   already installed. Check `cmake --version` in Developer PowerShell; CMake
   must be version 3.28 or newer. If it is older, update the CMake component
   with Visual Studio Installer or install CMake from
   [Kitware](https://cmake.org/download/) and make it available on `PATH`.
2. Install vcpkg. In PowerShell, clone and bootstrap it (skip the clone if you
   already have a vcpkg checkout):

   ```powershell
   $env:VCPKG_ROOT = "$env:USERPROFILE\vcpkg"
   git clone https://github.com/microsoft/vcpkg.git "$env:VCPKG_ROOT"
   & "$env:VCPKG_ROOT\bootstrap-vcpkg.bat"
   ```

   If you already have vcpkg installed, set `VCPKG_ROOT` to that directory and
   skip the `git clone` command. The `vcpkg.json` manifest pins the vcpkg
   registry baseline and requests SFML 3's Graphics feature. CMake
   automatically installs SFML and its required packages when you configure
   the project.
3. Open a **Developer PowerShell for Visual Studio** (or a terminal with the
   Visual Studio C++ tools and CMake on `PATH`), change to the project folder,
   and configure, build, and run:

   ```powershell
   cmake -S . -B build `
     -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT\scripts\buildsystems\vcpkg.cmake" `
     -DVCPKG_TARGET_TRIPLET=x64-windows
   cmake --build build --config Release
   .\build\Release\GameEngine.exe
   ```

   The first configure downloads and builds SFML and may take a few minutes.
   For a single-configuration CMake generator, run `.\build\GameEngine.exe`
   instead.

## macOS setup

1. Install the Xcode Command Line Tools if needed:

   ```sh
   xcode-select --install
   ```

2. Install [Homebrew](https://brew.sh/) if needed, then install CMake and SFML:

   ```sh
   brew update
   brew install cmake sfml
   ```

   Homebrew provides SFML 3 and its required dependencies for both Apple Silicon
   and Intel Macs. Install [Visual Studio Code](https://code.visualstudio.com/)
   if needed, or use `brew install --cask visual-studio-code`.
3. From the project folder, configure CMake to use the Homebrew SFML package,
   build, and run:

   ```sh
   cmake -S . -B build \
     -DCMAKE_PREFIX_PATH="$(brew --prefix sfml)"
   cmake --build build
   ./build/GameEngine
   ```

## Visual Studio Code

In [Visual Studio Code](https://code.visualstudio.com/), install these extensions:

- **CMake Tools** (`ms-vscode.cmake-tools`) to configure and build the project.
- **C/C++** (`ms-vscode.cpptools`) for C++ language support and debugging.

You can install both extensions from VS Code's Extensions view, or from a
terminal:

```sh
code --install-extension ms-vscode.cmake-tools
code --install-extension ms-vscode.cpptools
```

Open the project folder in VS Code and select a compiler kit with **CMake:
Select a Kit**:

- **Windows:** choose an MSVC x64 kit. Set the CMake toolchain file to
  `$env:VCPKG_ROOT\scripts\buildsystems\vcpkg.cmake` and set
  `VCPKG_TARGET_TRIPLET` to `x64-windows` in the CMake configure settings. The
  first configuration installs SFML from the project manifest.
- **macOS:** choose the Apple Clang kit. Set `CMAKE_PREFIX_PATH` to the output
  of `brew --prefix sfml` so CMake can find Homebrew's SFML package.

Then run **CMake: Configure** and **CMake: Build**, or use the platform-specific
terminal commands above. On Windows, use a Visual Studio Developer terminal so
the MSVC compiler and Windows SDK are available to CMake.
