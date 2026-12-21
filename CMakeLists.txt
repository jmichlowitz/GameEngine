cmake_minimum_required(VERSION 3.16)

project(GameEngine VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.2 REQUIRED COMPONENTS Widgets OpenGL OpenGLWidgets)

qt_add_executable(GameEngine
    src/main.cpp
    src/GameEngineView.cpp
    src/GameEngineView.h
)

target_link_libraries(GameEngine PRIVATE
    Qt6::Widgets
    Qt6::OpenGL
    Qt6::OpenGLWidgets
)
