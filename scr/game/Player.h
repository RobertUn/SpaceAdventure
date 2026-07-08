//
// Created by unrob on 08.07.2026.
//

#ifndef SPACE_ADVENTURE_PLAYER_H
#define SPACE_ADVENTURE_PLAYER_H

#include <iostream>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_rect.h>
#include <SDL3_image/SDL_image.h>

class Player {
private:
    SDL_Renderer *renderer = nullptr;
    SDL_Texture* player_texture = nullptr;
    SDL_FRect player_pos = {100, 100, 144, 144};

    //attributies
    float player_health = 100;
    float player_speed = 400;

public:
    Player(SDL_Renderer *renderer);
    ~Player();

    void handle_event(SDL_Event *event);
    void update(float delta_time);
    void draw_player();
};


#endif //SPACE_ADVENTURE_PLAYER_H