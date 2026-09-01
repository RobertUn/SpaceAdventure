//
// Created by unrob on 13.08.2026.
//

#ifndef SPACE_ADVENTURE_FONTS_H
#define SPACE_ADVENTURE_FONTS_H

#include <SDL3_ttf/SDL_ttf.h>
#include <iostream> // Для вывода ошибок в консоль

class Fonts {
private:
    TTF_Font* title_font = TTF_OpenFont("../assets/fonts/main_font.ttf", 150);
    TTF_Font* classic_font = TTF_OpenFont("../assets/fonts/main_font.ttf", 100);
    TTF_Font* little_font = TTF_OpenFont("../assets/fonts/main_font.ttf", 60);

    Fonts() = default;

    void free_resources() {
        if (title_font) {
            TTF_CloseFont(title_font);
            title_font = nullptr;
        }
        if (classic_font) {
            TTF_CloseFont(classic_font);
            classic_font = nullptr;
        }
        if (little_font) {
            TTF_CloseFont(little_font);
            little_font = nullptr;
        }
    }

    ~Fonts() {
        free_resources();
    }

    Fonts(const Fonts&) = delete;
    Fonts& operator=(const Fonts&) = delete;

public:
    static Fonts& get_instance() {
        static Fonts instance;
        return instance;
    }

    static TTF_Font* get_title() {
        Fonts& inst = get_instance();
        if (!inst.title_font) {
            std::cout << "Error loading title_font: " << SDL_GetError() << std::endl;
        }
        return inst.title_font;
    }

    static TTF_Font* get_classic() {
        Fonts& inst = get_instance();
        if (!inst.classic_font) {
            std::cout << "Error loading classic_font: " << SDL_GetError() << std::endl;
        }
        return inst.classic_font;
    }

    static TTF_Font* get_little() {
        Fonts& inst = get_instance();
        if (!inst.little_font) {
            std::cout << "Error loading little_font: " << SDL_GetError() << std::endl;
        }
        return inst.little_font;
    }

    static void unload() {
        get_instance().free_resources();
    }
};

#endif //SPACE_ADVENTURE_FONTS_H