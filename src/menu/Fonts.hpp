//
// Created by unrob on 13.08.2026.
//

#ifndef SPACE_ADVENTURE_FONTS_H
#define SPACE_ADVENTURE_FONTS_H

#include <SDL3_ttf/SDL_ttf.h>
#include <iostream> // Для вывода ошибок в консоль

class Fonts {
public:
    Fonts() = delete;

    // Шрифты загрузятся только при ПЕРВОМ вызове этих функций в рантайме
    static TTF_Font* get_title() {
        Fonts& inst = get_instance();
        if (!inst.title_font) {
            inst.title_font = TTF_OpenFont("../assets/fonts/main_font.ttf", 200);
            if (!inst.title_font) {
                std::cout << "Ошибка загрузки title_font: " << SDL_GetError() << std::endl;
            }
        }
        return inst.title_font;
    }

    static TTF_Font* get_classic() {
        Fonts& inst = get_instance();
        if (!inst.classic_font) {
            inst.classic_font = TTF_OpenFont("../assets/fonts/main_font.ttf", 100);
            if (!inst.classic_font) {
                std::cout << "Ошибка загрузки classic_font: " << SDL_GetError() << std::endl;
            }
        }
        return inst.classic_font;
    }

    static void unload() {
        get_instance().free_resources();
    }

private:
    TTF_Font* title_font = nullptr;
    TTF_Font* classic_font = nullptr;

    // Пустой конструктор, ничего не делает заранее
    Fonts(int) {}

    ~Fonts() {
        free_resources();
    }

    void free_resources() {
        if (title_font) {
            TTF_CloseFont(title_font);
            title_font = nullptr;
        }
        if (classic_font) {
            TTF_CloseFont(classic_font);
            classic_font = nullptr;
        }
    }

    static Fonts& get_instance() {
        static Fonts instance(0);
        return instance;
    }
};

#endif //SPACE_ADVENTURE_FONTS_H