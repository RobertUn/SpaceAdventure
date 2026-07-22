//
// Created by unrob on 17.07.2026.
//

#include "Mobs.h"

Bomber::Bomber(SDL_Renderer *renderer, const SDL_FRect &player_position, std::vector<GameEvent> *event_queue) :
    Enemy(renderer, player_position, event_queue, "bomb",
          "../assets/entities/Enemy Ship/Ship - Bomber.png",
          192.0f, 192.0f, 1, 600.0f, 200.0f) {
}

Fighter::Fighter(SDL_Renderer *renderer, const SDL_FRect &player_position, std::vector<GameEvent> *event_queue) :
    Enemy(renderer, player_position, event_queue, "bullet",
          "../assets/entities/Enemy Ship/Ship - Fighter.png",
          192.0f, 192.0f, 1, 600.0f, 200.0f) {
}

Frigate::Frigate(SDL_Renderer *renderer, const SDL_FRect &player_position, std::vector<GameEvent> *event_queue) :
    Enemy(renderer, player_position, event_queue, "spinning_bullet",
          "../assets/entities/Enemy Ship/Ship - Frigate.png",
          192.0f, 192.0f, 1, 600.0f, 200.0f) {
}

Scout::Scout(SDL_Renderer *renderer, const SDL_FRect &player_position, std::vector<GameEvent> *event_queue) :
    Enemy(renderer, player_position, event_queue, "bullet",
          "../assets/entities/Enemy Ship/Ship - Scout.png",
          192.0f, 192.0f, 1, 600.0f, 200.0f) {
}

Support::Support(SDL_Renderer *renderer, const SDL_FRect &player_position, std::vector<GameEvent> *event_queue) :
    Enemy(renderer, player_position, event_queue, "wave",
          "../assets/entities/Enemy Ship/Ship - Support.png",
          192.0f, 192.0f, 1, 600.0f, 200.0f) {
}

Torpedo::Torpedo(SDL_Renderer *renderer, const SDL_FRect &player_position, std::vector<GameEvent> *event_queue) :
    Enemy(renderer, player_position, event_queue, "enemy_rocket",
          "../assets/entities/Enemy Ship/Ship - Torpedo.png",
          192.0f, 192.0f, 1, 600.0f, 200.0f) {
}

