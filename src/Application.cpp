//
// Created by unrob on 08.07.2026.
//

#include "Application.h"
#include <iostream>
#include "game/Game.h"

void Application::process_application_events() {
    for (const auto& event : global_event_queue) {
        switch (event.event_type) {
            case GlobalEventType::START_NEW_GAME:
                back_state = ApplicationState::MAIN_MENU;
                delta_time = 0.0f;
                game = std::make_unique<Game>(renderer, WINDOW_WIDTH, WINDOW_HEIGHT);
                game->set_pause(false);
                current_menu = nullptr;
                break;
            case GlobalEventType::SETTINGS:
                back_state = current_menu->get_state();
                current_menu = MenusSystem::get_instance().get_menu(ApplicationState::SETTINGS, renderer, WINDOW_WIDTH, WINDOW_HEIGHT);
                break;
            case GlobalEventType::EXIT:
                if (back_state == current_menu->get_state()) back_state = ApplicationState::MAIN_MENU;
                current_menu = MenusSystem::get_instance().get_menu(back_state, renderer, WINDOW_WIDTH, WINDOW_HEIGHT);
                if (current_menu->get_state() != ApplicationState::PAUSE_MENU) {
                    //auto save game
                    RecordInterface::get_instance().update_records(GameAttributes::get_instance().total_score);
                    game = nullptr;
                }
                break;
            case GlobalEventType::EXIT_APPLICATION:
                exit_app = true;
                break;
            case GlobalEventType::CONTINUE_THIS_GAME:
                current_menu = nullptr;
                game->set_pause(false);
                break;
            case GlobalEventType::SAVE_GAME:
                std::cout << "Save Game was called" << std::endl;
                break;
            case GlobalEventType::LOAD_GAME:
                std::cout << "Load Game was called" << std::endl;
                break;
            case GlobalEventType::RECORD_MENU:
                back_state = current_menu->get_state();
                current_menu = MenusSystem::get_instance().get_menu(ApplicationState::RECORD_MENU, renderer, WINDOW_WIDTH, WINDOW_HEIGHT);
                break;
            case GlobalEventType::PAUSE_MENU:
                game->set_pause(true);
                current_menu = MenusSystem::get_instance().get_menu(ApplicationState::PAUSE_MENU, renderer, WINDOW_WIDTH, WINDOW_HEIGHT);;
                break;
            case GlobalEventType::GAME_OVER:
                RecordInterface::get_instance().update_records(GameAttributes::get_instance().total_score);
                game->set_pause(true);
                current_menu = MenusSystem::get_instance().get_menu(ApplicationState::GAME_OVER, renderer, WINDOW_WIDTH, WINDOW_HEIGHT);;
                break;
            case GlobalEventType::CHANGE_VALUE_VOLUME:
                total_volume_coefficient = event.float_data;
                std::cout << "Volume coefficient: " << total_volume_coefficient << std::endl;
                break;
            default:
                break;
        }
    }
    global_event_queue.clear();
}

SDL_AppResult Application::SDL_AppInit() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Couldn't initialize SDL!", SDL_GetError(), nullptr);
        return SDL_APP_FAILURE;
    }

    if (!TTF_Init()) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Couldn't initialize SDL ttf!", SDL_GetError(), nullptr);
        return SDL_APP_FAILURE;
    }

    if (!SDL_Init(SDL_INIT_AUDIO) || !MIX_Init()) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Couldn't initialize SDL audio!", SDL_GetError(), nullptr);
        return SDL_APP_FAILURE;
    }

    // if (SDL_CreateWindowAndRenderer("hello SDL3 with cmake", 1920, 1080, 0, &window, &renderer) == false || SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN) == false) {
    //     SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Couldn't create window/renderer!", SDL_GetError(), nullptr);
    //     return SDL_APP_FAILURE;
    // }
    if (SDL_CreateWindowAndRenderer("hello SDL3 with cmake", WINDOW_WIDTH, WINDOW_HEIGHT, 0, &window, &renderer) == false) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Couldn't create window/renderer!", SDL_GetError(), nullptr);
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderVSync(renderer, 1);

    mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);

    current_menu = MenusSystem::get_instance().get_menu(ApplicationState::MAIN_MENU, renderer, WINDOW_WIDTH, WINDOW_HEIGHT);
    music_manager = std::make_unique<MusicManager>(mixer, false);

    return SDL_APP_CONTINUE;
}

SDL_AppResult Application::SDL_AppEvent(SDL_Event *event) {
    switch (event->type) {
        case SDL_EVENT_QUIT:
            return SDL_APP_SUCCESS;
        case SDL_EVENT_KEY_DOWN:
            if (game) {
                if (event->key.key == SDLK_ESCAPE && !game->get_pause() && !game->get_bonus_menu() && !game->get_inventory()) {
                    GlobalEvent pause_event;
                    pause_event.event_type = GlobalEventType::PAUSE_MENU;
                    global_event_queue.push_back(pause_event);
                }
                else if (event->key.key == SDLK_ESCAPE && game->get_pause() && !game->get_bonus_menu() && !game->get_inventory()) {
                    GlobalEvent pause_event;
                    pause_event.event_type = GlobalEventType::CONTINUE_THIS_GAME;
                    global_event_queue.push_back(pause_event);
                }
                game->handle_event(event);
            }
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP:
        case SDL_EVENT_MOUSE_MOTION:
            if (current_menu) current_menu->handle_event(event, global_event_queue);
            if (game) game->handle_event(event);
            break;
        default:
            break;
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult Application::SDL_AppIterate() {
    Uint64 current_time = SDL_GetTicksNS();
    delta_time = (current_time - last_time) / 1000000000.0f;
    last_time = current_time;

    process_application_events();
    if (exit_app) return SDL_APP_SUCCESS;

    // очищаем прошлый кадр
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    if (game) {
        game->update(delta_time, global_event_queue);
        game->draw_game();
    }
    if (current_menu) {
        current_menu->update();
        current_menu->draw_menu();
    }
    music_manager->update(delta_time, static_cast<bool>(game), total_volume_coefficient);

    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;
}

void Application::SDL_AppQuit(SDL_AppResult result) {
    game.reset();
    current_menu.reset();
    Fonts::unload();
    TTF_Quit();

    if (renderer) {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }
    if (window) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }
    if (mixer) {
        MIX_DestroyMixer(mixer);
        mixer = nullptr;
    }
    MIX_Quit();

    std::cout << "Game Quit cleanly" << std::endl;
}
