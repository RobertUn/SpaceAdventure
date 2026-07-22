//
// Created by unrob on 08.07.2026.
//

#ifndef SPACE_ADVENTURE_PLAYER_H
#define SPACE_ADVENTURE_PLAYER_H

#include <iostream>
#include <vector>
#include <string>
#include "../GameEvent.h"
#include "../weapon/WeaponService.hpp"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_rect.h>
#include <SDL3_image/SDL_image.h>

class Player {
private:
    SDL_Renderer *renderer = nullptr;
    SDL_Texture* player_texture = nullptr;

    SDL_FRect player_position = {0, 0, 144, 144};;
    double player_angle;
    float player_health = 100;
    float player_speed = 1000;

    std::string current_weapon_type;
    float attack_interval;
    float attack_timer = 0.0f;

public:
    Player(SDL_Renderer *renderer);
    ~Player();

    void handle_event(SDL_Event *event);
    void update(float delta_time, std::vector<GameEvent> &events);
    void draw_player(float camera_x, float camera_y);

    SDL_FRect get_position();
    double get_player_angle() const;
    float get_texture_radius() const { return ((player_position.h + player_position.w) / 4.0f) * 0.7f; }
    SDL_FPoint get_texture_center() const { return SDL_FPoint{ player_position.x + (player_position.w / 2.0f), player_position.y + (player_position.h / 2.0f) }; }

    std::string get_current_weapon() const { return current_weapon_type; }
    void set_current_weapon(std::string& new_weapon) { current_weapon_type = std::move(new_weapon); }

    void take_damage(float damage) { player_health -= damage; }
    float get_health() const { return player_health; }
};


#endif //SPACE_ADVENTURE_PLAYER_H