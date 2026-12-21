# GameEngine

A minimal Qt 6 C++ game-engine window whose content is rendered with OpenGL. The
`GameEngineView` draws a colored 2D triangle using an OpenGL 3.3 core-profile
shader; there are no Qt-painted controls over the render area.
Hold the left and right arrow keys to rotate the triangle counter-clockwise and
clockwise, respectively.

## Build and run

Requires Qt 6.2 or newer with the Widgets, OpenGL, and OpenGLWidgets components,
plus CMake 3.16 or newer and a C++17 compiler.

```powershell
cmake -S . -B build
cmake --build build
.\build\Debug\GameEngine.exe
```

For a single-configuration generator, the executable is typically at
`.\build\GameEngine.exe`.

## VS Code

Install the recommended CMake Tools and C/C++ extensions. The workspace includes
an MSVC 2026 x64 kit and a Debug build configuration; use **CMake: Select a Kit**
to choose **GameEngine MSVC 2026 x64**, then press **F5** to build and debug the
`GameEngine` target. The configuration expects Qt at
`C:\Qt\6.10.3\msvc2022_64`; update `Qt6_DIR` in `.vscode/settings.json` and the
Qt `bin` path in `.vscode/launch.json` if your installation differs.

The triangle is drawn entirely by the OpenGL context and serves as the engine's
first render pass.
