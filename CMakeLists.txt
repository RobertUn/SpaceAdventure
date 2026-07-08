cmake_minimum_required(VERSION 3.20)
project(Space_Adventure)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)

add_executable(Space_Adventure
        scr/game/main.cpp
        scr/game/Game.cpp
        scr/game/Game.h
        scr/game/Player.cpp
        scr/game/Player.h
)

target_link_libraries(Space_Adventure PRIVATE
        SDL3::SDL3
        SDL3_image::SDL3_image
)