//
// Created by unrob on 09.07.2026.
//

#ifndef SPACE_ADVENTURE_GAME_H
#define SPACE_ADVENTURE_GAME_H

#include "player/Player.h"
#include "background/Background.h"
#include "player/upgrades/Upgrade.h"
#include "player/Healer.h"
#include "enemy/Mobs.h"
#include "weapon/WeaponSystem.hpp"
#include "hud/HotBar.h"
#include "hud/InfoBar.h"
#include "hud/Inventory.h"
#include <memory>
#include <vector>
#include "../Fonts.hpp"
#include "../GlobalEvent.h"
#include "total bonus/TotalBonusMenu.h"

class Game {
private:
    SDL_Renderer *renderer = nullptr;
    int window_width;
    int window_height;

    std::unique_ptr<Background> background;
    std::unique_ptr<HotBar> hotbar;
    std::unique_ptr<InfoBar> infobar;
    std::unique_ptr<Inventory> inventory;
    std::unique_ptr<TotalBonusMenu> total_bonus_menu;

    std::unique_ptr<Player> player;
    std::vector<std::unique_ptr<Shot>> player_shots;

    std::vector<GameEvent> game_event_queue;

    float camera_x = 0.0f;
    float camera_y = 0.0f;
    float camera_smooth_speed = 5.0f;

    float upgrade_spawn_timer = 0.0f;
    float upgrade_spawn_cooldown = 60.0f;
    std::vector<Upgrade> upgrades_in_game;

    float healer_spawn_timer = 0.0f;
    float healer_spawn_cooldown = 60.0f;
    std::vector<Healer> healers_in_game;

    float score_requirement_for_next_boss = 0.0f;
    std::unique_ptr<Enemy> boss;
    float enemy_spawn_timer = 0.0f;
    float enemy_spawn_cooldown = 2.0f;
    int enemy_limit = 100;
    std::vector<std::unique_ptr<Enemy>> enemies;
    std::vector<std::unique_ptr<Shot>> enemies_shots;

    int displayer_level = -1.0f;
    double displayer_score = -1.0f;
    SDL_Texture* level_texture{};
    SDL_Texture* score_texture{};

    bool is_paused = false;
    bool is_bonus_menu_open = false;
    bool is_inventory_open = false;

    void spawn_shot(const GameEvent& event);
    void spawn_enemy();
    void spawn_boss();
    void spawn_upgrade();
    void spawn_healer();

    void update_collisions(std::vector<GlobalEvent>& event_queue);
    void update_player_move(float delta_time);
    void update_timers(float delta_time);
    void update_clen();

    void update_score_textures();
    void draw_game_score();

    //test
    void print_game_stats() {
        std::cout << "--- GAME BONUSES ---" << std::endl;
        std::cout << "Speed Bonus: " << GameAttributes::get_instance().player_total_speed_bonus << std::endl;
        std::cout << "Damage Bonus: " << GameAttributes::get_instance().player_total_damage_bonus << std::endl;
        std::cout << "Shield Bonus: " << GameAttributes::get_instance().player_total_shield_bonus << std::endl;
        std::cout << "Attack Interval Bonus: " << GameAttributes::get_instance().player_total_attack_interval_bonus << std::endl;
        std::cout << "Damage Reduce Bonus: " << GameAttributes::get_instance().player_total_armor_bonus << std::endl;
        std::cout << "Score Bonus: " << GameAttributes::get_instance().player_total_score_bonus << std::endl;
        std::cout << "Health Bonus: " << GameAttributes::get_instance().player_total_health_bonus << std::endl;
        std::cout << "==========================================" << std::endl;
    }

    void print_player_stats() {
        std::cout << "--- PLAYER STATS ---" << std::endl;
        std::cout << "Current Health: " << player->get_player_attributes().current_health << std::endl;
        std::cout << "Current Shield: " << player->get_player_attributes().current_health_shield << std::endl;
        std::cout << "Attack Interval: " << player->get_player_attributes().attack_interval << std::endl;
        std::cout << "Damage Coeff: " << player->get_player_attributes().damage_coefficient << std::endl;
        std::cout << "Damage Reduce Coeff: " << player->get_player_attributes().damage_reduce_coefficient << std::endl;
        std::cout << "Max Health: " << player->get_player_attributes().max_health << std::endl;
        std::cout << "Max shield: " << player->get_player_attributes().max_health_shield << std::endl;
        std::cout << "Score Coeff: " << player->get_player_attributes().score_coefficient << std::endl;
        std::cout << "Speed: " << player->get_player_attributes().speed << std::endl;
        std::cout << "==========================================" << std::endl;
    }

public:
    Game(SDL_Renderer *renderer, int window_width, int window_height);
    ~Game();

    void update(float delta_time,  std::vector<GlobalEvent>& events);
    void process_game_events();
    void handle_event(SDL_Event *event);
    void draw_game();

    bool get_pause() const { return is_paused; };
    bool get_bonus_menu() const { return is_bonus_menu_open; };
    bool get_inventory() const { return is_inventory_open; };
    void set_pause(bool pause) { is_paused = pause; };
};

#endif //SPACE_ADVENTURE_GAME_H