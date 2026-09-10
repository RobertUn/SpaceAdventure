//
// Created by unrob on 10.09.2026.
//

#ifndef SPACE_ADVENTURE_RECORDMENU_H
#define SPACE_ADVENTURE_RECORDMENU_H

#include "BaseMenu.h"

class RecordMenu : public BaseMenu {
private:
    struct RecordInfo {
        SDL_Texture* texture = nullptr;
        SDL_FRect texture_position;
    };
    std::array<RecordInfo, 5> records;

    float padding = 60.0f;

public:
    RecordMenu(SDL_Renderer* renderer, int window_width, int window_height);
    ~RecordMenu() override;

    void draw_menu() override;
};


#endif //SPACE_ADVENTURE_RECORDMENU_H