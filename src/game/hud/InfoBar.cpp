//
// Created by unrob on 17.08.2026.
//

#include "InfoBar.h"
#include <vector>
#include <ranges>
#include "HotBar.h"
#include <cmath>

InfoBar::InfoBar(SDL_Renderer* renderer, int window_width, int window_height) :
    renderer(renderer), window_width(window_width), window_height(window_height) {
    idle_shell = IMG_LoadTexture(renderer, "../assets/player/HUD/InfoBar/shell_idle.png");
    info_bar_shell = IMG_LoadTexture(renderer, "../assets/player/HUD/InfoBar/shell_info_bar.png");
    health_bar = IMG_LoadTexture(renderer, "../assets/player/HUD/InfoBar/health_bar.png");
    shield_bar = IMG_LoadTexture(renderer, "../assets/player/HUD/InfoBar/shield_bar.png");

    idle_position.x +=  (static_cast<float>(window_width) / 40);
    idle_position.y +=  (static_cast<float>(window_height) / 40);
    idle_position.w = 128.0f;
    idle_position.h = 128.0f;

    shield_bar_position.x +=  ((static_cast<float>(window_width) / 40) + 128.0f);
    shield_bar_position.y +=  (static_cast<float>(window_height) / 40);
    shield_bar_position.w = 192.0f;
    shield_bar_position.h = 64.0f;

    health_bar_position.x +=  ((static_cast<float>(window_width) / 40) + 128.0f);
    health_bar_position.y +=  ((static_cast<float>(window_height) / 40)  + 48.0f);
    health_bar_position.w = 192.0f;
    health_bar_position.h = 64.0f;
}

InfoBar::~InfoBar() {
    if (idle_shell) { SDL_DestroyTexture(idle_shell); }
    if (info_bar_shell) { SDL_DestroyTexture(info_bar_shell); }
    if (health_bar) { SDL_DestroyTexture(health_bar); }
    if (shield_bar) { SDL_DestroyTexture(shield_bar); }
}

void InfoBar::update(float max_health, float current_health, float max_shield, float current_shield) {
    double health_ratio = (max_health > 0.0f) ? std::clamp(current_health / max_health, 0.0f, 1.0f) : 0.0f;
    double shield_ratio = (max_shield > 0.0f) ? std::clamp(current_shield / max_shield, 0.0f, 1.0f) : 0.0f;

    int health_index = (health_ratio == 0.0f) ? 0 : static_cast<int>(std::ceil(health_ratio * 5.0f));
    int shield_index = (shield_ratio == 0.0f) ? 0 : static_cast<int>(std::ceil(shield_ratio * 5.0f));

    sprite_health_rect.x = 48.0f * (5 - health_index);
    sprite_shield_rect.x = 48.0f * (5 - shield_index);
}

void InfoBar::draw_info_bar(SDL_Texture* player_texture) {
    SDL_RenderTexture(renderer, idle_shell, nullptr, &idle_position);
    SDL_RenderTexture(renderer, player_texture, nullptr, &idle_position);
    SDL_RenderTexture(renderer, info_bar_shell, nullptr, &health_bar_position);
    SDL_RenderTexture(renderer, health_bar, &sprite_health_rect, &health_bar_position);
    SDL_RenderTexture(renderer, info_bar_shell, nullptr, &shield_bar_position);
    SDL_RenderTexture(renderer, shield_bar, &sprite_shield_rect, &shield_bar_position);
}
