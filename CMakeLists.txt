cmake_minimum_required(VERSION 3.16)
project(Arkanoid LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

add_executable(arkanoid
    src/main.cpp
    src/Types.cpp
    src/Physics.cpp
    src/Game.cpp
)

target_include_directories(arkanoid PRIVATE src)

target_link_libraries(arkanoid PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)
