//
// Created by unrob on 16.08.2026.
//

#ifndef SPACE_ADVENTURE_GAMEATTRIBUTES_H
#define SPACE_ADVENTURE_GAMEATTRIBUTES_H
#include <algorithm>
#include <complex>

struct GameAttributes {
private:
    GameAttributes() = default;

public:
    GameAttributes(const GameAttributes&) = delete;
    GameAttributes& operator=(const GameAttributes&) = delete;

    static GameAttributes& get_instance() {
        static GameAttributes instance;
        return instance;
    }

    int game_level = 0;
    double total_score = 0.0f;

    //enemy
    float enemy_speed_coefficient = 1.0f;
    float enemy_health_coefficient = 1.0f;
    float enemy_damage_coefficient = 1.0;

    //player
    float player_total_speed_bonus = 1.0f;
    float player_total_damage_bonus = 10000.0f; //base: 1
    float player_total_shield_bonus = 1.0f;
    float player_total_attack_interval_bonus = 1.0f;
    float player_total_damage_reduce_bonus = 1.0f; //base: 1
    float player_total_score_bonus = 10.0f; //base: 1
    float player_total_health_bonus = 1.0f;

    void boss_killed() {
        game_level++;
        enemy_speed_coefficient = std::min(1.5f, 1.0f + 0.05f * game_level);
        enemy_health_coefficient = std::pow(1.25f, static_cast<float>(game_level));
        enemy_damage_coefficient = std::pow(1.1f, static_cast<float>(game_level));
    }

    float get_next_boss_score_requirement() {
        return 5000.f * std::pow(1.8f, static_cast<float>(game_level));
    }

    void increase_player_speed() { player_total_speed_bonus += 0.1f; }
    void increase_player_damage() { player_total_damage_bonus += 0.15f; }
    void increase_player_shield() { player_total_shield_bonus += 0.15f; }
    void increase_player_attack_interval() { player_total_attack_interval_bonus += 0.05f; }
    void increase_player_damage_reduce() { player_total_damage_reduce_bonus += 0.05f; }
    void increase_player_score() { player_total_score_bonus += 0.05f; }
    void increase_player_health() { player_total_health_bonus += 0.15f; }

    void reset_to_defaults() {
        game_level = 0;
        total_score = 0.0f;

        //enemy
        enemy_speed_coefficient = 1.0f;
        enemy_health_coefficient = 1.0f;
        enemy_damage_coefficient = 1.0;

        //player
        player_total_speed_bonus = 1.0f;
        player_total_damage_bonus = 10000.0f; //base: 1
        player_total_shield_bonus = 1.0f;
        player_total_attack_interval_bonus = 1.0f;
        player_total_damage_reduce_bonus = 1.0f; //base: 1
        player_total_score_bonus = 10.0f; //base: 1
        player_total_health_bonus = 1.0f;
    }
};

#endif //SPACE_ADVENTURE_GAMEATTRIBUTES_H