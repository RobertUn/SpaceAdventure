//
// Created by unrob on 17.07.2026.
//

#ifndef SPACE_ADVENTURE_MOBS_H
#define SPACE_ADVENTURE_MOBS_H

#include "Enemy.h"
#include <SDL3/SDL_render.h>
#include "../GameEvent.h"
#include <vector>

class Bomber : public Enemy {
public:
    Bomber(SDL_Renderer* renderer, const SDL_FRect& player_position, std::vector<GameEvent>* event_queue);
};

class Fighter : public Enemy {
public:
    Fighter(SDL_Renderer* renderer, const SDL_FRect& player_position, std::vector<GameEvent>* event_queue);
};

class Frigate : public Enemy {
public:
    Frigate(SDL_Renderer* renderer, const SDL_FRect& player_position, std::vector<GameEvent>* event_queue);
};

class Scout : public Enemy {
public:
    Scout(SDL_Renderer* renderer, const SDL_FRect& player_position, std::vector<GameEvent>* event_queue);
};

class Support : public Enemy {
public:
    Support(SDL_Renderer* renderer, const SDL_FRect& player_position, std::vector<GameEvent>* event_queue);
};

class Torpedo : public Enemy {
public:
    Torpedo(SDL_Renderer* renderer, const SDL_FRect& player_position, std::vector<GameEvent>* event_queue);
};

//BOSS
class BattleCruiser : public Enemy {
public:
    BattleCruiser(SDL_Renderer* renderer, const SDL_FRect& player_position, std::vector<GameEvent>* event_queue);
};

class Dreadnought : public Enemy {
public:
    Dreadnought(SDL_Renderer* renderer, const SDL_FRect& player_position, std::vector<GameEvent>* event_queue);
};


#endif //SPACE_ADVENTURE_MOBS_H