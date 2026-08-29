//
// Created by unrob on 24.08.2026.
//

#ifndef SPACE_ADVENTURE_TOTALBONUSSYSTEM_H
#define SPACE_ADVENTURE_TOTALBONUSSYSTEM_H

#include "../GameAttributes.hpp"
#include <string>
#include <vector>
#include <functional>
#include <array>
#include <iostream>

struct BonusConfig {
    std::string text;
    std::function<void()> apply_total_bonus;
};

class TotalBonusSystem {
private:
    std::array<BonusConfig, 7> creators;

    TotalBonusSystem() {
        register_all_bonus();
    }

    void register_all_bonus() {
        creators = {
            BonusConfig{
                "+10% speed",
                [](){ GameAttributes::get_instance().increase_player_speed(); }
            },
            BonusConfig{
                "+15% damage",
                [](){ GameAttributes::get_instance().increase_player_damage(); }
            },
            BonusConfig{
                "+15% max shield",
                [](){ GameAttributes::get_instance().increase_player_shield(); }
            },
            BonusConfig{
                "+5% attack speed",
                [](){ GameAttributes::get_instance().increase_player_attack_interval(); }
            },
            BonusConfig{
                "+5% maximum effective health",
                [](){ GameAttributes::get_instance().increase_player_armor(); }
            },
            BonusConfig{
                "+5% score coefficient",
                [](){ GameAttributes::get_instance().increase_player_score(); }
            },
            BonusConfig{
                "+15% max health",
                [](){ GameAttributes::get_instance().increase_player_health(); }
            }
        };
    }

public:
    static TotalBonusSystem& get_instance() {
        static TotalBonusSystem instance;
        return instance;
    }

    BonusConfig get_total_bonus(int total_bonus_index) {
        if (total_bonus_index >= 0 && total_bonus_index < 7) {
            auto it = creators[total_bonus_index];
            return it;
        }
        std::cerr << "Warning: Total bonus type '" << total_bonus_index << "' not found!" << std::endl;
        return BonusConfig{};
    }

    TotalBonusSystem(const TotalBonusSystem&) = delete;
    TotalBonusSystem& operator=(const TotalBonusSystem&) = delete;
};

#endif //SPACE_ADVENTURE_TOTALBONUSSYSTEM_H