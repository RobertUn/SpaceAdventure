//
// Created by unrob on 20.08.2026.
//

#include "Button.h"

Button::Button(SDL_Renderer* renderer, SDL_FRect position, GlobalEvent type) :
            renderer(renderer), button_position(position), button_type(type) {
    SDL_Surface* text_surface = TTF_RenderText_Blended(Fonts::get_classic(), ButtonType[static_cast<size_t>(button_type)].c_str(), 0, base_color);
    if (!text_surface) {
        SDL_Log("Failed to create surface: %s", SDL_GetError());
        return;
    }

    text_texture = SDL_CreateTextureFromSurface(renderer, text_surface);
    SDL_DestroySurface(text_surface);
    text_surface = nullptr;

    float text_w = 0, text_h = 0;
    SDL_GetTextureSize(text_texture, &text_w, &text_h);
    button_position.x -= text_w / 2.0f;
    button_position.w = text_w;
    button_position.h = text_h;
}

Button::Button(Button&& other) noexcept :
    renderer(other.renderer),
    text_texture(other.text_texture),
    button_position(other.button_position),
    button_type(other.button_type),
    base_color(other.base_color),
    selected_color(other.selected_color),
    selected(other.selected) {
    other.text_texture = nullptr;
}

Button& Button::operator=(Button&& other) noexcept {
    if (this != &other) {
        SDL_DestroyTexture(text_texture);
        renderer = other.renderer;
        text_texture = other.text_texture;
        button_position = other.button_position;
        button_type = other.button_type;
        base_color = other.base_color;
        selected_color = other.selected_color;
        selected = other.selected;
        other.text_texture = nullptr;
    }
    return *this;
}

Button::~Button() {
    SDL_DestroyTexture(text_texture);
}

void Button::update() {
    float mouse_x, mouse_y;
    SDL_GetMouseState(&mouse_x, &mouse_y);
    SDL_FPoint mouse_point = { mouse_x, mouse_y };

    if (SDL_PointInRectFloat(&mouse_point, &button_position)) {
        selected = true;
    }
    else {
        selected = false;
    }
}

void Button::handle_event(SDL_Event *application_event, std::vector<GlobalEvent>& events) {
    if (application_event->type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        if (application_event->button.button == SDL_BUTTON_LEFT && selected) {
            events.push_back(button_type);
            std::cout << 1 << std::endl;
        }
    }
}

void Button::draw_button() {
    if (!text_texture) return;

    SDL_Color current_color = selected ? selected_color : base_color;
    SDL_SetTextureColorMod(text_texture, current_color.r, current_color.g, current_color.b);
    SDL_RenderTexture(renderer, text_texture, nullptr, &button_position);
}