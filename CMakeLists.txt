cmake_minimum_required(VERSION 3.28)

project(GameEngine VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 CONFIG REQUIRED COMPONENTS Graphics)

add_executable(GameEngine
    src/main.cpp
    src/Application.cpp
    src/Renderer.cpp
    src/Window.cpp
)

target_link_libraries(GameEngine PRIVATE SFML::Graphics)
