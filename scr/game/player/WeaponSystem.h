//
// Created by unrob on 14.07.2026.
//

#ifndef SPACE_ADVENTURE_WEAPONSYSTEM_H
#define SPACE_ADVENTURE_WEAPONSYSTEM_H

#include <iostream>
#include <string>
#include <functional>
#include <memory>
#include <unordered_map>

#include "Shot.h"

struct ShotConfig {
    float attack_interval; // Интервал атак (уникальный для каждого типа)
    std::function<std::unique_ptr<Shot>()> create; // Функция создания объекта
};

// Основная структура с 4 членами
struct WeaponSystem {
    ShotConfig basic_shot;
    ShotConfig plasma_shot;
    ShotConfig rocket_shot;
    ShotConfig laser_shot;

    // Метод вызова конструктора по имени (в runtime)
    std::unique_ptr<Shot> create_by_name(const std::string& name) {
        if (name == "basic" && basic_shot.create) return basic_shot.create();
        if (name == "plasma" && plasma_shot.create) return plasma_shot.create();
        if (name == "rocket" && rocket_shot.create) return rocket_shot.create();
        if (name == "laser" && laser_shot.create) return laser_shot.create();

        std::cerr << "Warning: Weapon name '" << name << "' not found or not initialized!" << std::endl;
        return nullptr; // Если имя не распознано
    }

    // Метод для получения интервала атаки по имени оружия
    float get_interval_by_name(const std::string& name) {
        if (name == "basic") return basic_shot.attack_interval;
        if (name == "plasma") return plasma_shot.attack_interval;
        if (name == "rocket") return rocket_shot.attack_interval;
        if (name == "laser") return laser_shot.attack_interval;
        return 0.0f;
    }
};

// WeaponSystem.h
class WeaponFactory {
private:
    std::unordered_map<std::string,
        std::function<std::unique_ptr<Shot>(SDL_Renderer*, const SDL_FRect&, double)>> creators;

    WeaponFactory() {
        register_all_weapons();
    }

    void register_all_weapons() {
        creators["basic"] = [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
            return std::make_unique<BasicShot>(
                renderer, position, angle,
                "../assets/player/Main ship weapons/Main ship weapon - Projectile - Auto cannon bullet.png"
            );
        };

        creators["plasma"] = [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
            return std::make_unique<PlasmaShot>(
                renderer, position, angle,
                "../assets/player/Main ship weapons/Main ship weapon - Projectile - Big Space Gun.png"
            );
        };

        creators["rocket"] = [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
            return std::make_unique<RocketShot>(
                renderer, position, angle,
                "../assets/player/Main ship weapons/Main ship weapon - Projectile - Rocket.png"
            );
        };

        creators["laser"] = [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
            return std::make_unique<LaserShot>(
                renderer, position, angle,
                "../assets/player/Main ship weapons/Main ship weapon - Projectile - Zapper.png"
            );
        };
    }

public:
    // Делаем методы публичными!
    static WeaponFactory& get_instance() {
        static WeaponFactory instance;
        return instance;
    }

    std::unique_ptr<Shot> create_weapon(
        const std::string& weapon_name,
        SDL_Renderer* renderer,
        const SDL_FRect& position,
        double angle) {

        auto it = creators.find(weapon_name);
        if (it != creators.end()) {
            return it->second(renderer, position, angle);
        }

        std::cerr << "Warning: Weapon type '" << weapon_name << "' not found!" << std::endl;
        return nullptr;
    }

    bool has_weapon(const std::string& weapon_name) const {
        return creators.contains(weapon_name);
    }

    WeaponFactory(const WeaponFactory&) = delete;
    WeaponFactory& operator=(const WeaponFactory&) = delete;
};


#endif //SPACE_ADVENTURE_WEAPONSYSTEM_H