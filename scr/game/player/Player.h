//
// Created by unrob on 08.07.2026.
//

#ifndef SPACE_ADVENTURE_PLAYER_H
#define SPACE_ADVENTURE_PLAYER_H

#include <iostream>
#include "WeaponSystem.h"
#include <vector>
#include <string>
#include "../GameEvent.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_rect.h>
#include <SDL3_image/SDL_image.h>

class Player {
private:
    SDL_Renderer *renderer = nullptr;
    SDL_Texture* player_texture = nullptr;
    WeaponSystem weapon_system;

    SDL_FRect player_position = {0, 0, 144, 144};;
    double player_degrees;
    float player_health = 100;
    float player_speed = 1000;

    std::string current_weapon = "rocket";
    float attack_interval;
    float attack_timer = 0.0f;

public:
    Player(SDL_Renderer *renderer);
    ~Player();

    void handle_event(SDL_Event *event);
    void update(float delta_time, std::vector<GameEvent> &events);
    void draw_player(float camera_x, float camera_y);
    std::unique_ptr<Shot> spawn_shot() { return weapon_system.create_by_name(current_weapon); }

    SDL_FRect get_position();
    double get_degrees() const;
    std::string get_current_weapon() const { return current_weapon; }
    void set_current_weapon(std::string& new_weapon) { current_weapon = new_weapon; }
};


#endif //SPACE_ADVENTURE_PLAYER_H