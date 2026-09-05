//
// Created by unrob on 03.09.2026.
//

#include "SettingsMenu.h"

#include <algorithm>

#include "BaseMenu.h"
#include <format>

SettingsMenu::SettingsMenu(SDL_Renderer* renderer, int window_width, int window_height) :
        BaseMenu(renderer, ApplicationState::SETTINGS , std::vector{GlobalEventType::EXIT}, window_width, window_height) {
    float track_width = static_cast<float>(window_width) / 4;
    float track_height = static_cast<float>(window_height) / 120;
    track_position = {
        static_cast<float>(window_width) / 2 - track_width / 2,
        static_cast<float>(window_height) / 3 - track_height / 3,
        track_width,
        track_height
    };

    float thumb_width = static_cast<float>(window_width) / 100;
    float thumb_height = static_cast<float>(window_height) / 30;
    thumb_position = {
        static_cast<float>(window_width) / 2 - thumb_width / 2,
        static_cast<float>(window_height) / 3 - thumb_height / 3,
        thumb_width,
        thumb_height
    };

    value_texture_position = {
        static_cast<float>(window_width) / 2,
        static_cast<float>(window_height) / 3 - 60,
        0,
        0
    };

    update_value_texture();
}

SettingsMenu::~SettingsMenu() {
    if (title_texture) SDL_DestroyTexture(title_texture);
    if (value_texture) SDL_DestroyTexture(value_texture);
}

void SettingsMenu::update_value_texture() {
    if (value_texture) SDL_DestroyTexture(value_texture);

    SDL_Surface *surface = TTF_RenderText_Solid(Fonts::get_classic(),
        std::format("{}%", value_volume * 100).c_str(), 0, {255, 255, 255, 255});
    value_texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);

    float text_w = 0, text_h = 0;
    SDL_GetTextureSize(value_texture, &text_w, &text_h);
    value_texture_position.x = window_width / 2 - text_w / 2;
    value_texture_position.y = window_height / 3 - text_h / 3 - 60;
    value_texture_position.w = text_w;
    value_texture_position.h = text_h;
}

void SettingsMenu::update_value_volume(std::vector<GlobalEvent> &event_queue) {
    GlobalEvent change_value_volume_event;
    change_value_volume_event.event_type = GlobalEventType::CHANGE_VALUE_VOLUME;
    change_value_volume_event.float_data = value_volume;
    event_queue.push_back(change_value_volume_event);
}

void SettingsMenu::update_thumb_position(float mouse_x) {
    float min_x = track_position.x;
    float max_x = track_position.x + track_position.w - thumb_position.w;

    thumb_position.x = std::clamp(mouse_x - thumb_position.w / 2.0f, min_x, max_x);
    float normalized = (thumb_position.x - min_x) / (max_x - min_x);
    value_volume = normalized * 2.0f;
}

void SettingsMenu::handle_event(SDL_Event *application_event, std::vector<GlobalEvent> &event_queue) {
    BaseMenu::handle_event(application_event, event_queue);

    if (application_event->type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        if (application_event->button.button == SDL_BUTTON_LEFT) {
            SDL_FPoint click_pos = { application_event->button.x, application_event->button.y };
            SDL_FRect thumb_hitbox = thumb_position;
            float padding = 30.0f; // Расширение на 15px в каждую сторону (суммарно +30 к ширине/высоте)
            thumb_hitbox.x -= padding;
            thumb_hitbox.y -= padding;
            thumb_hitbox.w += padding * 2.0f;
            thumb_hitbox.h += padding * 2.0f;
            if (SDL_PointInRectFloat(&click_pos, &thumb_hitbox)) {
                is_dragging = true;
                update_value_texture();
                update_value_volume(event_queue);
                update_thumb_position(click_pos.x);
            }
            else if (SDL_PointInRectFloat(&click_pos, &track_position)) {
                is_dragging = true;
                update_value_texture();
                update_value_volume(event_queue);
                update_thumb_position(click_pos.x);
            }
        }
    }
    else if (application_event->type == SDL_EVENT_MOUSE_BUTTON_UP) {
        if (application_event->button.button == SDL_BUTTON_LEFT) {
            is_dragging = false;
        }
    }
    else if (application_event->type == SDL_EVENT_MOUSE_MOTION) {
        if (is_dragging) {
            update_value_texture();
            update_value_volume(event_queue);
            update_thumb_position(application_event->motion.x);
        }
    }
}

void SettingsMenu::draw_menu() {
    BaseMenu::draw_menu();

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &track_position);
    SDL_RenderFillRect(renderer, &thumb_position);

    SDL_RenderTexture(renderer, value_texture, nullptr, &value_texture_position);
}
