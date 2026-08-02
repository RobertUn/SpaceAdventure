cmake_minimum_required(VERSION 3.20)
project(Space_Adventure)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)

add_executable(Space_Adventure
        scr/main.cpp
        scr/Application.cpp
        scr/Application.h
        scr/game/Game.h
        scr/game/Game.cpp
        scr/game/player/Player.cpp
        scr/game/player/Player.h
        scr/game/Game.cpp
        scr/game/Game.h
        scr/game/background/Background.cpp
        scr/game/background/Background.h
        scr/game/Weapon/Shot.cpp
        scr/game/Weapon/Shot.h
        scr/game/GameEvent.h
        scr/game/Weapon/WeaponSystem.hpp
        scr/game/enemy/Enemy.cpp
        scr/game/enemy/Enemy.h
        scr/game/enemy/Mobs.cpp
        scr/game/enemy/Mobs.h
        scr/game/enemy/MobsSystem.hpp
        scr/game/hud/HotBar.cpp
        scr/game/hud/HotBar.h
        scr/game/player/UpgradeDataManager.hpp
        scr/game/player/UpgradesManager.cpp
        scr/game/player/UpgradesManager.h
)

target_link_libraries(Space_Adventure PRIVATE
        SDL3::SDL3
        SDL3_image::SDL3_image
)