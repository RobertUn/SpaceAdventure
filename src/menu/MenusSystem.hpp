//
// Created by unrob on 23.08.2026.
//

#ifndef SPACE_ADVENTURE_MENUSSYSTEM_H
#define SPACE_ADVENTURE_MENUSSYSTEM_H

#include "Menus.h"
#include <array>
#include <functional>
#include <memory>

class MenusSystem {
private:
    std::array<std::function<std::unique_ptr<BaseMenu>(SDL_Renderer *renderer,
        int window_width, int window_height)>, 6> creators;

    MenusSystem() {
        register_all_menus();
    }

    void register_all_menus() {
        creators = {
            [](SDL_Renderer *renderer, int window_width, int window_height) {
                return std::make_unique<MainMenu>(renderer, window_width, window_height);
            },
            [](SDL_Renderer *renderer, int window_width, int window_height) {
                return std::make_unique<PauseMenu>(renderer, window_width, window_height);
            },
            [](SDL_Renderer *renderer, int window_width, int window_height) {
                return std::make_unique<GameOver>(renderer, window_width, window_height);
            },
            [](SDL_Renderer *renderer, int window_width, int window_height) {
                return std::make_unique<SettingsMenu>(renderer, window_width, window_height);
            },
            [](SDL_Renderer *renderer, int window_width, int window_height) {
                return std::make_unique<RecordMenu>(renderer, window_width, window_height);
            },
            [](SDL_Renderer *renderer, int window_width, int window_height) {
                return std::make_unique<EndGame>(renderer, window_width, window_height);
            }
        };
    }

public:
    static MenusSystem& get_instance() {
        static MenusSystem instance;
        return instance;
    }

    std::unique_ptr<BaseMenu> get_menu(ApplicationState state, SDL_Renderer *renderer,
        int window_width, int window_height) const {

        size_t menu_index = static_cast<size_t>(state);
        if (menu_index < creators.size()) {
            auto it = creators[menu_index](renderer, window_width, window_height);
            return it;
        }
        std::cerr << "Warning: Menu type '" << menu_index << "' not found!" << std::endl;
        return nullptr;
    }

    MenusSystem(const MenusSystem&) = delete;
    MenusSystem& operator=(const MenusSystem&) = delete;
};


#endif //SPACE_ADVENTURE_MENUSSYSTEM_H