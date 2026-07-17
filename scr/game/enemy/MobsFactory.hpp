//
// Created by unrob on 17.07.2026.
//

#ifndef SPACE_ADVENTURE_MOBSSYSTEM_HPP
#define SPACE_ADVENTURE_MOBSSYSTEM_HPP

#include <functional>
#include <memory>
#include "Mobs.h"
#include <array>
#include "iostream"


//for test 2 enemy
class MobsFactory {
private:
    std::array<std::function<std::unique_ptr<Enemy>(SDL_Renderer* renderer,
            const SDL_FRect& player_position, std::vector<GameEvent>* event_queue)>, 6> creators;

    MobsFactory() {
        register_all_mobs();
    }

    void register_all_mobs() {
        creators = {
            [](SDL_Renderer* renderer, const SDL_FRect& player_position, std::vector<GameEvent>* event_queue) {
                return std::make_unique<Bomber>(
                    renderer, player_position, event_queue);
            },
            [](SDL_Renderer* renderer, const SDL_FRect& player_position, std::vector<GameEvent>* event_queue) {
                return std::make_unique<Fighter>(
                    renderer, (player_position), event_queue);
            },
            [](SDL_Renderer* renderer, const SDL_FRect& player_position, std::vector<GameEvent>* event_queue) {
                return std::make_unique<Frigate>(
                    renderer, player_position, event_queue);
            },
            [](SDL_Renderer* renderer, const SDL_FRect& player_position, std::vector<GameEvent>* event_queue) {
                return std::make_unique<Scout>(
                    renderer, player_position, event_queue);
            },
            [](SDL_Renderer* renderer, const SDL_FRect& player_position, std::vector<GameEvent>* event_queue) {
                return std::make_unique<Support>(
                    renderer, player_position, event_queue);
            },
            [](SDL_Renderer* renderer, const SDL_FRect& player_position, std::vector<GameEvent>* event_queue) {
                return std::make_unique<Torpedo>(
                    renderer, player_position, event_queue);
            }
        };
    }

public:
    static MobsFactory& get_instance() {
        static MobsFactory instance;
        return instance;
    }

    std::unique_ptr<Enemy> create_mob(int mod_index, SDL_Renderer* renderer,
        const SDL_FRect& player_position, std::vector<GameEvent>* event_queue) {

        if (mod_index >= 0 && mod_index < 6) {
            auto it = creators[mod_index](renderer, player_position, event_queue);
            return it;
        }
        std::cerr << "Warning: Mob type '" << mod_index << "' not found!" << std::endl;
        return nullptr;
    }

    MobsFactory(const MobsFactory&) = delete;
    MobsFactory& operator=(const MobsFactory&) = delete;
};

uint32_t xorshift32() {
    static uint32_t x = 2463534242;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return static_cast<int>(x);
}

#endif //SPACE_ADVENTURE_MOBSSYSTEM_HPP