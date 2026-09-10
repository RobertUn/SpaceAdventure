cmake_minimum_required(VERSION 3.20)
project(Space_Adventure)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)
find_package(SDL3_ttf CONFIG REQUIRED)
find_package(SDL3_mixer CONFIG REQUIRED)

add_executable(Space_Adventure
        src/main.cpp
        src/Application.cpp
        src/Application.h
        src/game/Game.h
        src/game/Game.cpp
        src/game/player/Player.cpp
        src/game/player/Player.h
        src/game/Game.cpp
        src/game/Game.h
        src/game/background/Background.cpp
        src/game/background/Background.h
        src/game/Weapon/Shot.cpp
        src/game/Weapon/Shot.h
        src/game/GameEvent.h
        src/game/Weapon/WeaponSystem.hpp
        src/game/enemy/Enemy.cpp
        src/game/enemy/Enemy.h
        src/game/enemy/Mobs.cpp
        src/game/enemy/Mobs.h
        src/game/enemy/MobsSystem.hpp
        src/game/hud/HotBar.cpp
        src/game/hud/HotBar.h
        src/game/player/upgrades/UpgradeDataManager.hpp
        src/game/player/upgrades/UpgradesManager.cpp
        src/game/player/upgrades/UpgradesManager.h
        src/game/player/upgrades/Upgrade.cpp
        src/game/player/upgrades/Upgrade.h
        src/menu/BaseMenu.cpp
        src/menu/BaseMenu.h
        src/GlobalEvent.h
        src/Fonts.hpp
        src/game/GameAttributes.hpp
        src/game/hud/InfoBar.cpp
        src/game/hud/InfoBar.h
        src/game/player/Healer.cpp
        src/game/player/Healer.h
        src/menu/Button.cpp
        src/menu/Button.h
        src/menu/Menus.cpp
        "src/game/total bonus/TotalBonusMenu.cpp"
        "src/game/total bonus/TotalBonusMenu.h"
        "src/game/total bonus/TotalBonus.cpp"
        "src/game/total bonus/TotalBonus.h"
        "src/game/total bonus/TotalBonusSystem.hpp"
        src/game/hud/Inventory.cpp
        src/game/hud/Inventory.h
        src/Sounds/MusicManager.cpp
        src/Sounds/MusicManager.h
        src/menu/SettingsMenu.cpp
        src/menu/SettingsMenu.h
        src/interfaces/RecordInterface.hpp
        src/menu/RecordMenu.cpp
        src/menu/RecordMenu.h
)

target_link_libraries(Space_Adventure PRIVATE
        SDL3::SDL3
        SDL3_image::SDL3_image
        SDL3_ttf::SDL3_ttf
        SDL3_mixer::SDL3_mixer
)