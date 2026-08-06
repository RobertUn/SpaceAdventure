//
// Created by unrob on 31.07.2026.
//

#ifndef SPACE_ADVENTURE_WEAPONUPGRADE_H
#define SPACE_ADVENTURE_WEAPONUPGRADE_H

#include <SDL3/SDL_events.h>
#include <map>
#include <type_traits>
#include <memory>
#include <array>
#include <optional>
#include "iostream"

enum class UpgradeType {
    Weapon = 0, Engine = 1, Shield = 2
};

enum class WeaponType {
    //player нумеруются только его пушки, остальным нумерация не нужна
    Basic = 0, Plasma = 1, PlayerRocket = 2, Laser = 3,
    //enemy
    Bomb, Ray, EnemyRocket, SpinningBullet, Wave,
    //boss
    BossRocket, BossWave
};

enum class EngineType {
    Basic = 0, Plasma = 1, Burst = 2, Supercharged = 3
};

enum class ShieldType {
    Basic = 0, Sphere = 1, God = 2, Round = 3
};

struct UpgradeInfo {
    bool is_unlocked;
    int total_frames;
    float size_frame;
    char* upgrade_file_path;

    //необязательные параметры
    float speed_bonus = 0.0f;
    float damage_bonus = 0.0f;
    float health_shield_bonus = 0.0f;
    float fire_rate_bonus = 0.0f;
    float damage_reduce_bonus = 0.0f;
    float score_bonus = 0.0f;
    float health_bonus = 0.0f;
};

struct EngineEffects {
    char* idle_file_path;
    int idle_total_frames;
    float size_idle_frame;

    char* powering_file_path;
    int powering_total_frames;
    float size_powering_frame;
};

struct PlayerUpgrades {
    const UpgradeInfo* weapon;
    const UpgradeInfo* engine;
    const UpgradeInfo* shield;
};

template<typename T>
concept UpgradeSubtype = std::is_same_v<T, WeaponType> ||
                         std::is_same_v<T, EngineType> ||
                         std::is_same_v<T, ShieldType>;

class UpgradeDataManager {
private:
    std::array<std::array<std::unique_ptr<UpgradeInfo>, 4>, 3> upgrades_data;
    std::array<EngineEffects, 4> engine_effects_data;

    UpgradeDataManager() {
        set_default_upgrade();
        set_default_engines_effects();
    }

    ~UpgradeDataManager() = default;

    UpgradeDataManager(const UpgradeDataManager&) = delete;
    UpgradeDataManager& operator=(const UpgradeDataManager&) = delete;

    template<UpgradeSubtype T>
    static constexpr size_t get_subtype_index(T subtype) {
        return static_cast<size_t>(subtype);
    }

    static std::unique_ptr<UpgradeInfo> create_upgrade(
        bool unlocked,
        int frames,
        float size,
        const char* path,
        float speed = 0.0f,
        float damage = 0.0f,
        float shield = 0.0f,
        float fireRate = 0.0f,
        float damageReduce = 0.0f,
        float score = 0.0f,
        float health = 0.0f
    ) {
        auto info = std::make_unique<UpgradeInfo>();
        info->is_unlocked = unlocked;
        info->total_frames = frames;
        info->size_frame = size;
        info->upgrade_file_path = strdup(path);
        info->speed_bonus = speed;
        info->damage_bonus = damage;
        info->health_shield_bonus = shield;
        info->fire_rate_bonus = fireRate;
        info->damage_reduce_bonus = damageReduce;
        info->score_bonus = score;
        info->health_bonus = health;
        return info;
    }

    void set_default_upgrade() {
        // Все оружие
        set_upgrade_info(UpgradeType::Weapon, WeaponType::Basic,
        create_upgrade(true, 7, 48,
    "../assets/player/Main Ship/Main Ship - Weapons/Main Ship - Weapons - Auto Cannon.png"));
        set_upgrade_info(UpgradeType::Weapon, WeaponType::Plasma,
        create_upgrade(true, 12, 48,
    "../assets/player/Main Ship/Main Ship - Weapons/Main Ship - Weapons - Big Space Gun.png"));
        set_upgrade_info(UpgradeType::Weapon, WeaponType::PlayerRocket,
        create_upgrade(true, 17, 48,
    "../assets/player/Main Ship/Main Ship - Weapons/Main Ship - Weapons - Rockets.png"));
        set_upgrade_info(UpgradeType::Weapon, WeaponType::Laser,
        create_upgrade(false, 14, 48,
    "../assets/player/Main Ship/Main Ship - Weapons/Main Ship - Weapons - Zapper.png"));

        // Все двигатели
        set_upgrade_info(UpgradeType::Engine, EngineType::Basic,
            create_upgrade(true, 1, 48,
                "../assets/player/Main Ship/Main Ship - Engines/Main Ship - Engines - Base Engine.png"));
        set_upgrade_info(UpgradeType::Engine, EngineType::Plasma,
            create_upgrade(false, 1, 48,
                "../assets/player/Main Ship/Main Ship - Engines/Main Ship - Engines - Big Pulse Engine.png"));
        set_upgrade_info(UpgradeType::Engine, EngineType::Burst,
        create_upgrade(false, 1, 48,
            "../assets/player/Main Ship/Main Ship - Engines/Main Ship - Engines - Burst Engine.png"));
        set_upgrade_info(UpgradeType::Engine, EngineType::Supercharged,
        create_upgrade(false, 1, 48,
            "../assets/player/Main Ship/Main Ship - Engines/Main Ship - Engines - Supercharged Engine.png"));

        // Все щиты
        set_upgrade_info(UpgradeType::Shield, ShieldType::Basic,
        create_upgrade(true, 10, 64,
            "../assets/player/Main Ship/Main Ship - Shields/Main Ship - Shields - Front Shield.png"));
        set_upgrade_info(UpgradeType::Shield, ShieldType::Sphere,
        create_upgrade(false, 6, 64,
            "../assets/player/Main Ship/Main Ship - Shields/Main Ship - Shields - Front and Side Shield.png"));
        set_upgrade_info(UpgradeType::Shield, ShieldType::God,
        create_upgrade(false, 10, 64,
            "../assets/player/Main Ship/Main Ship - Shields/Main Ship - Shields - Invincibility Shield.png"));
        set_upgrade_info(UpgradeType::Shield, ShieldType::Round,
        create_upgrade(false, 12, 64,
            "../assets/player/Main Ship/Main Ship - Shields/Main Ship - Shields - Round Shield.png"));
    }
    void set_default_engines_effects() {
        engine_effects_data[0] = EngineEffects{"../assets/player/Main Ship/Main Ship - Engine Effects/Main Ship - Engines - Base Engine - Idle.png", 3, 48,
            "../assets/player/Main Ship/Main Ship - Engine Effects/Main Ship - Engines - Base Engine - Powering.png", 4, 48};
        engine_effects_data[1] = EngineEffects{"../assets/player/Main Ship/Main Ship - Engine Effects/Main Ship - Engines - Big Pulse Engine - Idle.png", 4, 48,
            "../assets/player/Main Ship/Main Ship - Engine Effects/Main Ship - Engines - Big Pulse Engine - Powering.png", 4, 48};
        engine_effects_data[2] = EngineEffects{"../assets/player/Main Ship/Main Ship - Engine Effects/Main Ship - Engines - Burst Engine - Idle.png", 7, 48,
            "../assets/player/Main Ship/Main Ship - Engine Effects/Main Ship - Engines - Burst Engine - Powering.png", 6, 48};
        engine_effects_data[3] = EngineEffects{"../assets/player/Main Ship/Main Ship - Engine Effects/Main Ship - Engines - Supercharged Engine - Idle.png", 4, 48,
            "../assets/player/Main Ship/Main Ship - Engine Effects/Main Ship - Engines - Supercharged Engine - Powering.png", 4, 48};
    }

public:
    static UpgradeDataManager& get_instance() {
        static UpgradeDataManager instance;
        return instance;
    }

    // Шаблонный метод для любого типа подтипа
    template<UpgradeSubtype T>
    const UpgradeInfo* get_upgrade_info(UpgradeType type, T subtype) const {
        size_t type_index = static_cast<size_t>(type);
        size_t subtype_index = get_subtype_index(subtype);

        if (type_index >= upgrades_data.size() || subtype_index >= upgrades_data[type_index].size()) {
            return nullptr;
        }

        return upgrades_data[type_index][subtype_index].get();
    }

    EngineEffects get_engine_effects_info(EngineType type) const {
        size_t type_index = static_cast<size_t>(type);

        if (type_index >= engine_effects_data.size()) {
            return engine_effects_data[0];
        }

        return engine_effects_data[type_index];
    }

    template<UpgradeSubtype Weapon, UpgradeSubtype Engine, UpgradeSubtype Shield>
    PlayerUpgrades get_player_upgrades(Weapon weapon, Engine engine, Shield shield) const {
        return {
            .weapon = get_upgrade_info(UpgradeType::Weapon, weapon),
            .engine = get_upgrade_info(UpgradeType::Engine, engine),
            .shield = get_upgrade_info(UpgradeType::Shield, shield)
        };
    }

    template<UpgradeSubtype T>
    void set_upgrade_info(UpgradeType type, T subtype, std::unique_ptr<UpgradeInfo> info) {
        size_t type_index = static_cast<size_t>(type);
        size_t subtype_index = static_cast<size_t>(subtype);

        if (type_index >= upgrades_data.size() || subtype_index >= upgrades_data[type_index].size()) {
            return ;
        }

        upgrades_data[type_index][subtype_index] = std::move(info);
    }

    template<UpgradeSubtype T>
    void update_upgrade_info(
        UpgradeType type,
        T subtype,
        std::optional<bool> is_unlocked = std::nullopt,
        std::optional<int> total_frames = std::nullopt,
        std::optional<float> size_frame = std::nullopt,
        std::optional<const char*> upgrade_file_path = std::nullopt,
        std::optional<float> speed_bonus = std::nullopt,
        std::optional<float> damage_bonus = std::nullopt,
        std::optional<float> health_shield_bonus = std::nullopt,
        std::optional<float> fire_rate_bonus = std::nullopt,
        std::optional<float> damage_reduce_bonus = std::nullopt,
        std::optional<float> score_bonus = std::nullopt,
        std::optional<float> health_bonus = std::nullopt
    ) {
        auto* existing_info = get_upgrade_info(type, subtype);
        if (!existing_info) return;

        auto new_info = std::make_unique<UpgradeInfo>(*existing_info); // Копируем существующий

        if (is_unlocked.has_value()) new_info->is_unlocked = is_unlocked.value();
        if (total_frames.has_value()) new_info->total_frames = total_frames.value();
        if (size_frame.has_value()) new_info->size_frame = size_frame.value();
        if (upgrade_file_path.has_value()) {
            if (new_info->upgrade_file_path) {
                free(new_info->upgrade_file_path);
            }
            new_info->upgrade_file_path = strdup(upgrade_file_path.value());
        }
        if (speed_bonus.has_value()) new_info->speed_bonus = speed_bonus.value();
        if (damage_bonus.has_value()) new_info->damage_bonus = damage_bonus.value();
        if (health_shield_bonus.has_value()) new_info->health_shield_bonus = health_shield_bonus.value();
        if (fire_rate_bonus.has_value()) new_info->fire_rate_bonus = fire_rate_bonus.value();
        if (damage_reduce_bonus.has_value()) new_info->damage_reduce_bonus = damage_reduce_bonus.value();
        if (score_bonus.has_value()) new_info->score_bonus = score_bonus.value();
        if (health_bonus.has_value()) new_info->health_bonus = health_bonus.value();

        set_upgrade_info(type, subtype, std::move(new_info));
    }
};

#endif //SPACE_ADVENTURE_WEAPONUPGRADE_H