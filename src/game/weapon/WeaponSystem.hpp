#ifndef SPACE_ADVENTURE_WEAPONSYSTEM_HPP
#define SPACE_ADVENTURE_WEAPONSYSTEM_HPP

#include <iostream>
#include <string>
#include <functional>
#include <memory>
#include <unordered_map>
#include "Shot.h"
#include "../player/upgrades/UpgradeDataManager.hpp"

// Данные о конкретном типе оружия: интервал + лямбда-фабрика
struct ShotConfig {
    float attack_interval{};
    std::function<std::unique_ptr<Shot>(SDL_Renderer*, const SDL_FRect&, double)> create;
};

class WeaponSystem {
private:
    // Хранилище всей конфигурации и фабрик оружия
    //std::unordered_map<WeaponType, ShotConfig> weapons;
    std::array<ShotConfig, 12> weapons;

    WeaponSystem() {
        register_all_weapons();
    }

    void register_all_weapons() {
        //PLAYER_SHOTS
        weapons = {
            ShotConfig{
                0.6f, // attack_interval
                [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                    return std::make_unique<BasicShot>(
                        renderer, position, angle);
                }
            },
            ShotConfig{
                0.15f, // attack_interval
                [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                    return std::make_unique<BasicShot>(
                        renderer, position, angle);
                }
            },
            ShotConfig{
                0.8f, // attack_interval
                [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                    return std::make_unique<PlasmaShot>(
                        renderer, position, angle);
                }
            },
            ShotConfig{
                0.5f, // attack_interval
                [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                    return std::make_unique<PlayerRocketShot>(
                        renderer, position, angle);
                }
            },
            ShotConfig{
                0.2f, // attack_interval
                [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                    return std::make_unique<LaserShot>(
                        renderer, position, angle);
                }
            },


            //ENEMY_SHOTS
            ShotConfig{
                1.5f, // attack_interval
                [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                    return std::make_unique<BombShot>(
                        renderer, position, angle);
                }
            },
            ShotConfig{
                2.2f, // attack_interval
                [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                    return std::make_unique<RayShot>(
                        renderer, position, angle);
                }
            },
            ShotConfig{
                1.5f, // attack_interval
                [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                    return std::make_unique<EnemyRocketShot>(
                        renderer, position, angle);
                }
            },
            ShotConfig{
                1.2f, // attack_interval
                [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                    return std::make_unique<SpinningBulletShot>(
                        renderer, position, angle);
                }
            },
            ShotConfig{
                1.9f, // attack_interval
                [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                    return std::make_unique<WaveShot>(
                        renderer, position, angle);
                }
            },


            //BOSS_SHOTS
            ShotConfig{
                0.4f, // attack_interval
                [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                    return std::make_unique<BossRocketShot>(
                        renderer, position, angle);
                }
            },
            ShotConfig{
                0.25f, // attack_interval
                [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                    return std::make_unique<BossWaveShot>(
                        renderer, position, angle);
                }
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
    std::unique_ptr<Shot> create_shot(const WeaponType name, SDL_Renderer* renderer,
        const SDL_FRect& position, double angle) {
        int weapon_index = static_cast<int>(name);
        auto it = weapons[weapon_index];
        return it.create(renderer, position, angle);

        //std::cerr << "Warning: Weapon type '" << name << "' not found or not initialized!" << std::endl;
        std::cerr << "Warning: Weapon type '" << "' not found or not initialized!" << std::endl;
        return nullptr;
    }

    // 2. Получение интервала атаки
    float get_interval_by_name(const WeaponType name) const {
        int weapon_index = static_cast<int>(name);
        auto it = weapons[weapon_index];
        return it.attack_interval;
    }

    WeaponSystem(const WeaponSystem&) = delete;
    WeaponSystem& operator=(const WeaponSystem&) = delete;
};

#endif //SPACE_ADVENTURE_WEAPONSYSTEM_HPP