//
// Created by unrob on 17.08.2026.
//

#ifndef SPACE_ADVENTURE_INFOBAR_H
#define SPACE_ADVENTURE_INFOBAR_H

#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>

class InfoBar {
private:
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* idle_shell = nullptr;
    SDL_Texture* info_bar_shell = nullptr;
    SDL_Texture* idle = nullptr;
    SDL_Texture* health_bar = nullptr;
    SDL_Texture* shield_bar = nullptr;

    int window_width;
    int window_height;
    SDL_FRect idle_position{};
    SDL_FRect health_bar_position{};
    SDL_FRect shield_bar_position{};
    SDL_FRect sprite_health_rect = {0, 0, 48, 48};
    SDL_FRect sprite_shield_rect = {0, 0, 48, 48};

public:
    InfoBar(SDL_Renderer* renderer, int window_width, int window_height);
    ~InfoBar();

    void update(float max_health, float current_health, float max_shield, float current_shield);
    void draw_info_bar(SDL_Texture* player_texture);
};


#endif //SPACE_ADVENTURE_INFOBAR_H