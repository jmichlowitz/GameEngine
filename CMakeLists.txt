# Use Qt's CMake helpers, available with the project's supported CMake baseline.
cmake_minimum_required(VERSION 3.16)

project(GameEngine VERSION 1.0 LANGUAGES CXX)

# The source uses C++17 language features and standard library facilities.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Require the Qt modules used by the main window and its OpenGL render widget.
find_package(Qt6 6.2 REQUIRED COMPONENTS Widgets OpenGL OpenGLWidgets)

# Build the GUI application from its entry point and the custom render widget.
qt_add_executable(GameEngine
    src/main.cpp
    src/GameEngineView.cpp
    src/GameEngineView.h
)

# Link the Qt UI and OpenGL modules used by the executable.
target_link_libraries(GameEngine PRIVATE
    Qt6::Widgets
    Qt6::OpenGL
    Qt6::OpenGLWidgets
)
