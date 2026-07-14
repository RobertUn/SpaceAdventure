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
    ShotConfig big_gun_shot;
    ShotConfig rocket_shot;
    ShotConfig laser_shot;

    // Метод вызова конструктора по имени (в runtime)
    std::unique_ptr<Shot> create_by_name(const std::string& name) {
        if (name == "basic" && basic_shot.create) return basic_shot.create();
        if (name == "big_gun" && big_gun_shot.create) return big_gun_shot.create();
        if (name == "rocket" && rocket_shot.create) return rocket_shot.create();
        if (name == "laser" && laser_shot.create) return laser_shot.create();

        std::cerr << "Warning: Weapon name '" << name << "' not found or not initialized!" << std::endl;
        return nullptr; // Если имя не распознано
    }

    // Метод для получения интервала атаки по имени оружия
    float get_interval_by_name(const std::string& name) {
        if (name == "basic") return basic_shot.attack_interval;
        if (name == "big_gun") return big_gun_shot.attack_interval;
        if (name == "rocket") return rocket_shot.attack_interval;
        if (name == "laser") return laser_shot.attack_interval;
        return 0.0f;
    }
};


#endif //SPACE_ADVENTURE_WEAPONSYSTEM_H