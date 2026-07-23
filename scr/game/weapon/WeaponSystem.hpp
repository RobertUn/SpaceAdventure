#ifndef SPACE_ADVENTURE_WEAPONSYSTEM_HPP
#define SPACE_ADVENTURE_WEAPONSYSTEM_HPP

#include <iostream>
#include <string>
#include <functional>
#include <memory>
#include <unordered_map>

#include "Shot.h"

// Данные о конкретном типе оружия: интервал + лямбда-фабрика
struct ShotConfig {
    float attack_interval{};
    std::function<std::unique_ptr<Shot>(SDL_Renderer*, const SDL_FRect&, double)> create;
};

class WeaponSystem {
private:
    // Хранилище всей конфигурации и фабрик оружия
    std::unordered_map<std::string, ShotConfig> weapons;

    WeaponSystem() {
        register_all_weapons();
    }

    void register_all_weapons() {
        //PLAYER_SHOTS
        weapons["basic"] = {
            0.15f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<BasicShot>(
                    renderer, position, angle);
            }
        };

        weapons["plasma"] = {
            0.8f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<PlasmaShot>(
                    renderer, position, angle);
            }
        };

        weapons["player_rocket"] = {
            0.5f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<PlayerRocketShot>(
                    renderer, position, angle);
            }
        };

        weapons["laser"] = {
            0.2f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<LaserShot>(
                    renderer, position, angle);
            }
        };


        //ENEMY_SHOTS
        weapons["bomb"] = {
            1.5f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<BombShot>(
                    renderer, position, angle);
            }
        };

        weapons["ray"] = {
            2.2f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<RayShot>(
                    renderer, position, angle);
            }
        };

        weapons["enemy_rocket"] = {
            1.5f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<EnemyRocketShot>(
                    renderer, position, angle);
            }
        };

        weapons["spinning_bullet"] = {
            1.2f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<SpinningBulletShot>(
                    renderer, position, angle);
            }
        };

        weapons["wave"] = {
            1.9f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<WaveShot>(
                    renderer, position, angle);
            }
        };


        //BOSS_SHOTS
        weapons["boss_rocket"] = {
            0.4f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<BossRocketShot>(
                    renderer, position, angle);
            }
        };

        weapons["boss_wave"] = {
            0.25f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<BossWaveShot>(
                    renderer, position, angle);
            }
        };
    }

public:
    // Единая точка доступа (Синглтон)
    static WeaponSystem& get_instance() {
        static WeaponSystem instance;
        return instance;
    }

    // 1. Выстрел (создание снаряда)
    std::unique_ptr<Shot> create_shot(
        const std::string& name,
        SDL_Renderer* renderer,
        const SDL_FRect& position,
        double angle) 
    {
        auto it = weapons.find(name);
        if (it != weapons.end() && it->second.create) {
            return it->second.create(renderer, position, angle);
        }

        std::cerr << "Warning: Weapon type '" << name << "' not found or not initialized!" << std::endl;
        return nullptr;
    }

    // 2. Получение интервала атаки
    float get_interval_by_name(const std::string& name) const {
        auto it = weapons.find(name);
        if (it != weapons.end()) {
            return it->second.attack_interval;
        }
        return 1.0f; // Дефолтный интервал, если имя не найдено
    }

    // 3. Проверка существования пушки
    bool has_weapon(const std::string& name) const {
        return weapons.contains(name);
    }

    WeaponSystem(const WeaponSystem&) = delete;
    WeaponSystem& operator=(const WeaponSystem&) = delete;
};

#endif //SPACE_ADVENTURE_WEAPONSYSTEM_HPP