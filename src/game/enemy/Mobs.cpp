//
// Created by unrob on 17.07.2026.
//

#include "Mobs.h"

Bomber::Bomber(SDL_Renderer *renderer, const SDL_FRect &player_position, std::vector<GameEvent> *event_queue) :
    Enemy(renderer, player_position, event_queue, WeaponType::Bomb,
          "../assets/entities/Enemy Ship/Ship - Bomber.png",
          192.0f, 192.0f, 1, 540.0f, 80.0f, 150.0) {
}

Fighter::Fighter(SDL_Renderer *renderer, const SDL_FRect &player_position, std::vector<GameEvent> *event_queue) :
    Enemy(renderer, player_position, event_queue, WeaponType::SpinningBullet,
          "../assets/entities/Enemy Ship/Ship - Fighter.png",
          160.0f, 160.0f, 1, 750.0f, 50.0f, 250.0) {
}

Frigate::Frigate(SDL_Renderer *renderer, const SDL_FRect &player_position, std::vector<GameEvent> *event_queue) :
    Enemy(renderer, player_position, event_queue, WeaponType::Ray,
          "../assets/entities/Enemy Ship/Ship - Frigate.png",
          256.0f, 256.0f, 1, 270.0f, 250.0f, 400.0) {
}

Scout::Scout(SDL_Renderer *renderer, const SDL_FRect &player_position, std::vector<GameEvent> *event_queue) :
    Enemy(renderer, player_position, event_queue, WeaponType::SpinningBullet,
          "../assets/entities/Enemy Ship/Ship - Scout.png",
          128.0f, 128.0f, 1, 1050.0f, 20.0f, 100.0) {
}

Support::Support(SDL_Renderer *renderer, const SDL_FRect &player_position, std::vector<GameEvent> *event_queue) :
    Enemy(renderer, player_position, event_queue, WeaponType::Wave,
          "../assets/entities/Enemy Ship/Ship - Support.png",
          208.0f, 208.0f, 1, 600.0f, 100.0f, 350.0) {
}

Torpedo::Torpedo(SDL_Renderer *renderer, const SDL_FRect &player_position, std::vector<GameEvent> *event_queue) :
    Enemy(renderer, player_position, event_queue, WeaponType::EnemyRocket,
          "../assets/entities/Enemy Ship/Ship - Torpedo.png",
          176.0f, 176.0f, 1, 600.0f, 60.0f, 200.0) {
}


//BOSS
BattleCruiser::BattleCruiser(SDL_Renderer *renderer, const SDL_FRect &player_position, std::vector<GameEvent> *event_queue) :
    Enemy(renderer, player_position, event_queue, WeaponType::BossRocket,
          "../assets/entities/Enemy Ship/BossShip - Battlecruiser - Base.png",
          384.0f, 384.0f, 1, 360.0f, 2500, 2000.0) {
}

Dreadnought::Dreadnought(SDL_Renderer *renderer, const SDL_FRect &player_position, std::vector<GameEvent> *event_queue) :
    Enemy(renderer, player_position, event_queue, WeaponType::BossWave,
          "../assets/entities/Enemy Ship/BossShip - Dreadnought - Base.png",
          640.0f, 640.0f, 1, 180.0f, 6000.0f, 3500.0) {
}

