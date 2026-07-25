#ifndef SPACE_ADVENTURE_WEAPONSYSTEM_HPP
#define SPACE_ADVENTURE_WEAPONSYSTEM_HPP

#include <iostream>
#include <string>
#include <functional>
#include <memory>
#include <unordered_map>
#include "Shot.h"
#include <map>

enum class WeaponType {
    //player
    Basic, Plasma, PlayerRocket, Laser,
    //enemy
    Bomb, Ray, EnemyRocket, SpinningBullet, Wave,
    //boss
    BossRocket, BossWave
};

//for player
struct WeaponInfo {
    bool is_unlocked;
    char* upgrade_file_path;
};

inline std::map<WeaponType, WeaponInfo> weapon_unlocked_list = {
    {WeaponType::Basic, WeaponInfo{true, "../assets/player/Main ship weapons/Main ship weapon - Projectile - Auto cannon bullet.png"}},
    {WeaponType::Plasma, WeaponInfo{true, "../assets/player/Main ship weapons/Main ship weapon - Projectile - Big Space Gun.png"}},
    {WeaponType::PlayerRocket, WeaponInfo{true, "../assets/player/Main ship weapons/Main ship weapon - Projectile - Rocket.png"}},
    {WeaponType::Laser, WeaponInfo{false, "../assets/player/Main ship weapons/Main ship weapon - Projectile - Zapper.png"}}
};

// Данные о конкретном типе оружия: интервал + лямбда-фабрика
struct ShotConfig {
    float attack_interval{};
    std::function<std::unique_ptr<Shot>(SDL_Renderer*, const SDL_FRect&, double)> create;
};

class WeaponSystem {
private:
    // Хранилище всей конфигурации и фабрик оружия
    std::unordered_map<WeaponType, ShotConfig> weapons;

    WeaponSystem() {
        register_all_weapons();
    }

    void register_all_weapons() {
        //PLAYER_SHOTS
        weapons[WeaponType::Basic] = {
            0.15f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<BasicShot>(
                    renderer, position, angle);
            }
        };

        weapons[WeaponType::Plasma] = {
            0.8f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<PlasmaShot>(
                    renderer, position, angle);
            }
        };

        weapons[WeaponType::PlayerRocket] = {
            0.5f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<PlayerRocketShot>(
                    renderer, position, angle);
            }
        };

        weapons[WeaponType::Laser] = {
            0.2f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<LaserShot>(
                    renderer, position, angle);
            }
        };


        //ENEMY_SHOTS
        weapons[WeaponType::Bomb] = {
            1.5f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<BombShot>(
                    renderer, position, angle);
            }
        };

        weapons[WeaponType::Ray] = {
            2.2f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<RayShot>(
                    renderer, position, angle);
            }
        };

        weapons[WeaponType::EnemyRocket] = {
            1.5f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<EnemyRocketShot>(
                    renderer, position, angle);
            }
        };

        weapons[WeaponType::SpinningBullet] = {
            1.2f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<SpinningBulletShot>(
                    renderer, position, angle);
            }
        };

        weapons[WeaponType::Wave] = {
            1.9f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<WaveShot>(
                    renderer, position, angle);
            }
        };


        //BOSS_SHOTS
        weapons[WeaponType::BossRocket] = {
            0.4f, // attack_interval
            [](SDL_Renderer* renderer, const SDL_FRect& position, double angle) {
                return std::make_unique<BossRocketShot>(
                    renderer, position, angle);
            }
        };

        weapons[WeaponType::BossWave] = {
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
        const WeaponType name,
        SDL_Renderer* renderer,
        const SDL_FRect& position,
        double angle) 
    {
        auto it = weapons.find(name);
        if (it != weapons.end() && it->second.create) {
            return it->second.create(renderer, position, angle);
        }

        //std::cerr << "Warning: Weapon type '" << name << "' not found or not initialized!" << std::endl;
        std::cerr << "Warning: Weapon type '" << "' not found or not initialized!" << std::endl;
        return nullptr;
    }

    // 2. Получение интервала атаки
    float get_interval_by_name(const WeaponType name) const {
        auto it = weapons.find(name);
        if (it != weapons.end()) {
            return it->second.attack_interval;
        }
        return 1.0f; // Дефолтный интервал, если имя не найдено
    }

    // 3. Проверка существования пушки
    bool has_weapon(const WeaponType name) const {
        return weapons.contains(name);
    }

    WeaponSystem(const WeaponSystem&) = delete;
    WeaponSystem& operator=(const WeaponSystem&) = delete;
};

#endif //SPACE_ADVENTURE_WEAPONSYSTEM_HPP