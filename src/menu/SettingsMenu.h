//
// Created by unrob on 03.09.2026.
//

#ifndef SPACE_ADVENTURE_SETTINGSMENU_H
#define SPACE_ADVENTURE_SETTINGSMENU_H

#include "BaseMenu.h"

class SettingsMenu : public BaseMenu {
private:
    SDL_FPoint mouse_position{};
    SDL_FRect track_position{}; // ось ползунка
    SDL_FRect thumb_position{}; // сам ползунок
    float value_volume = 1.0f;
    SDL_FRect value_texture_position{};
    SDL_Texture* value_texture = nullptr;

    bool is_dragging = false;

    void update_value_texture();
    void update_value_volume(std::vector<GlobalEvent> &event_queue);
    void update_thumb_position(float mouse_x);

public:
    SettingsMenu(SDL_Renderer* renderer, int window_width, int window_height);
    ~SettingsMenu() override;
    
    void handle_event(SDL_Event *application_event, std::vector<GlobalEvent> &event_queue) override;
    void draw_menu() override;

    float get_value_volume() const { return value_volume; }
};


#endif //SPACE_ADVENTURE_SETTINGSMENU_H