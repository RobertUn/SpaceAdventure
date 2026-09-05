//
// Created by unrob on 09.07.2026.
//

#include "Game.h"

#include <algorithm>
#include <iostream>
#include <random>

#include "GameAttributes.hpp"
#include "enemy/MobsSystem.hpp"
#include <format>
#include <SDL3_ttf/SDL_ttf.h>

Game::Game(SDL_Renderer *renderer, int window_width, int window_height) : renderer(renderer),
                                                                          window_width(window_width), window_height(window_height) {
        player = std::make_unique<Player>(renderer);
        background = std::make_unique<Background>(renderer);
        hotbar = std::make_unique<HotBar>(renderer, &game_event_queue, window_width, window_height);
        infobar = std::make_unique<InfoBar>(renderer, window_width, window_height);

        score_requirement_for_next_boss = GameAttributes::get_instance().get_next_boss_score_requirement();
}

Game::~Game() {
    SDL_DestroyTexture(level_texture);
    SDL_DestroyTexture(score_texture);
    UpgradeDataManager::get_instance().reset_to_defaults();
    GameAttributes::get_instance().reset_to_defaults();
}

void Game::spawn_shot(const GameEvent& event) {
    std::unique_ptr<Shot> new_shot;
    auto& factory = WeaponSystem::get_instance();

    if (event.event_type == GameEventType::SPAWN_PLAYER_BULLET) {
        new_shot = factory.create_shot(
            player->get_current_weapon(),
            renderer,
            player->get_position(),
            player->get_player_angle()
        );
        player_shots.push_back(std::move(new_shot));
    }
    else if (event.event_type == GameEventType::SPAWN_ENEMY_BULLET) {
        new_shot = factory.create_shot(
            event.weapon_type,
            renderer,
            event.rect_data,
            event.double_data
        );
        enemies_shots.push_back(std::move(new_shot));
    }

}

void Game::spawn_enemy() {
    std::unique_ptr<Enemy> new_enemy;
    auto& factory = MobsSystem::get_instance();

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib(0, 5);
    int mob_index = distrib(gen);

    new_enemy = factory.create_mob(mob_index, renderer, player->get_position(), &game_event_queue);
    if (new_enemy) {
        enemies.push_back(std::move(new_enemy));
    }
}

void Game::spawn_boss() {
    enemies.clear();
    enemies_shots.clear();
    enemy_limit = 0;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib(6, 7);
    int boss_index = distrib(gen);

    boss = MobsSystem::get_instance().create_mob(boss_index, renderer, player->get_position(), &game_event_queue);
}

void Game::spawn_upgrade() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> type_dist(0, 2);
    auto random_type = static_cast<UpgradeType>(type_dist(gen));

    SubtypeVariant random_subtype;

    switch (random_type) {
        case UpgradeType::Weapon: {
            std::uniform_int_distribution<int> distrib(1, 4);
            random_subtype = static_cast<WeaponType>(distrib(gen));
            break;
        }
        case UpgradeType::Engine:{
            std::uniform_int_distribution<int> distrib(1, 4);
            random_subtype = static_cast<EngineType>(distrib(gen));
            break;

        }
        case UpgradeType::Shield: {
            std::uniform_int_distribution<int> distrib(1, 4);
            random_subtype = static_cast<ShieldType>(distrib(gen));
            break;
        }
        default:
            random_subtype = WeaponType::Basic;
            break;
    }

    upgrades_in_game.emplace_back(renderer, player->get_position(), random_type, random_subtype);
}

void Game::spawn_healer() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> type_dist(0, 1);
    auto random_type = static_cast<HealerType>(type_dist(gen));

    healers_in_game.emplace_back(renderer, player->get_position(), random_type);
}

void Game::update_collisions(std::vector<GlobalEvent>& event_queue) {
    //collisions
    for (auto& player_shot : player_shots) {
        if (player_shot->is_dead()) { continue; }

        for (auto& enemy : enemies) {
            if (enemy->is_dead()) { continue; }

            SDL_FPoint ps_center = player_shot->get_texture_center();
            SDL_FPoint e_center = enemy->get_texture_center();
            float dx = ps_center.x - e_center.x;
            float dy = ps_center.y - e_center.y;
            float distance = (dx * dx) + (dy * dy);
            float sum_radius = ((player_shot->get_texture_radius() + enemy->get_texture_radius())
                * (player_shot->get_texture_radius() + enemy->get_texture_radius()));

            if (distance <= sum_radius) {
                enemy->take_damage(player_shot->get_damage() * player->get_player_attributes().damage_coefficient);
                player_shot->destroy();
                if (enemy->get_health() <= 0.0f) {
                    GameAttributes::get_instance().total_score += (enemy->get_score() * player->get_player_attributes().score_coefficient);
                    //std::cout << GameAttributes::get_instance().total_score << std::endl;
                    enemy->destroy();
                }
                break;
            }
        }

        if (boss) {
            if (boss->is_dead()) { continue; }

            SDL_FPoint ps_center = player_shot->get_texture_center();
            SDL_FPoint b_center = boss->get_texture_center();
            float dx = ps_center.x - b_center.x;
            float dy = ps_center.y - b_center.y;
            float distance = (dx * dx) + (dy * dy);
            float sum_radius = ((player_shot->get_texture_radius() + boss->get_texture_radius())
                * (player_shot->get_texture_radius() + boss->get_texture_radius()));

            if (distance <= sum_radius) {
                boss->take_damage(player_shot->get_damage() * player->get_player_attributes().damage_coefficient);
                player_shot->destroy();
                if (boss->get_health() <= 0.0f) {
                    GameAttributes::get_instance().total_score += (boss->get_score() * player->get_player_attributes().score_coefficient);
                    //std::cout << GameAttributes::get_instance().total_score << std::endl;
                    boss->destroy();
                    is_paused = true;
                    is_bonus_menu_open = true;
                    total_bonus_menu = std::make_unique<TotalBonusMenu>(renderer, window_width, window_height);
                }
                break;
            }
        }
    }

    SDL_FPoint p_center = player->get_texture_center();
    float p_radius = player->get_texture_radius();
    for (auto& enemy_shot: enemies_shots) {
        if (enemy_shot->is_dead()) { continue; }

        SDL_FPoint es_center = enemy_shot->get_texture_center();
        float es_radius = enemy_shot->get_texture_radius();
        float dx = p_center.x - es_center.x;
        float dy = p_center.y - es_center.y;
        float distance = (dx * dx) + (dy * dy);
        float sum_radius = (p_radius + es_radius) * (p_radius + es_radius);

        if (distance <= sum_radius) {
            player->take_damage(enemy_shot->get_damage() * GameAttributes::get_instance().enemy_damage_coefficient);
            enemy_shot->destroy();
            if (player->get_player_attributes().current_health <= 0.0f) {
                //обработка конца игры
                GlobalEvent end_game_event;
                end_game_event.event_type = GlobalEventType::GAME_OVER;
                // сюда же прокидываем текущие очки
                event_queue.push_back(end_game_event);
                return;
            }
        }
    }

    for (auto& upgrade : upgrades_in_game) {
        if (upgrade.is_dead()) { continue; }

        SDL_FPoint u_center = upgrade.get_texture_center();
        float u_radius = upgrade.get_texture_radius();
        float dx = p_center.x - u_center.x;
        float dy = p_center.y - u_center.y;
        float distance = (dx * dx) + (dy * dy);
        float sum_radius = (p_radius + u_radius) * (p_radius + u_radius);

        if (distance <= sum_radius) {
            upgrade.unlock();
            upgrade.destroy();
        }
    }

    for (auto& healer : healers_in_game) {
        if (healer.is_dead()) { continue; }

        SDL_FPoint h_center = healer.get_texture_center();
        float h_radius = healer.get_texture_radius();
        float dx = p_center.x - h_center.x;
        float dy = p_center.y - h_center.y;
        float distance = (dx * dx) + (dy * dy);
        float sum_radius = (p_radius + h_radius) * (p_radius + h_radius);

        if (distance <= sum_radius) {
            player->take_health(healer.get_healer_type());
            healer.destroy();
        }
    }
}

void Game::update_player_move(float delta_time) {
    //move
    SDL_FRect player_pos = player->get_position();

    float target_x = player_pos.x + (player_pos.w / 2.0f) - (static_cast<float>(window_width) / 2.0f);
    float target_y = player_pos.y + (player_pos.h / 2.0f) - (static_cast<float>(window_height) / 2.0f);
    camera_x += (target_x - camera_x) * camera_smooth_speed * delta_time;
    camera_y += (target_y - camera_y) * camera_smooth_speed * delta_time;
}

void Game::update_timers(float delta_time) {
    enemy_spawn_timer += delta_time;
    if (enemy_spawn_timer >= enemy_spawn_cooldown && enemies.size() < enemy_limit) {
        spawn_enemy();
        enemy_spawn_timer -= enemy_spawn_cooldown;
    }

    upgrade_spawn_timer += delta_time;
    if (upgrade_spawn_timer >= upgrade_spawn_cooldown) {
        spawn_upgrade();
        upgrade_spawn_timer -= upgrade_spawn_cooldown;
    }

    healer_spawn_timer += delta_time;
    if (healer_spawn_timer >= healer_spawn_cooldown) {
        spawn_healer();
        healer_spawn_timer -= healer_spawn_cooldown;
    }

}

void Game::update_clen() {
    //clear
    player_shots.erase(
        std::ranges::remove_if(player_shots,
                               [](const std::unique_ptr<Shot>& shot) {
                                   return shot->is_dead();
                               }
        ).begin(),
        player_shots.end()
    );

    enemies.erase(
    std::ranges::remove_if(enemies,
                           [](const std::unique_ptr<Enemy>& enemy) {
                               return enemy->is_dead();
                           }
    ).begin(),
    enemies.end()
    );

    if (boss) {
        if (boss->is_dead()) {
            boss = nullptr;
            enemy_limit = 100;
            GameAttributes::get_instance().boss_killed();
            score_requirement_for_next_boss = GameAttributes::get_instance().get_next_boss_score_requirement();
        }
    }

    enemies_shots.erase(
    std::ranges::remove_if(enemies_shots,
                           [](const std::unique_ptr<Shot>& shot) {
                               return shot->is_dead();
                           }
    ).begin(),
    enemies_shots.end()
    );

    upgrades_in_game.erase(
        std::ranges::remove_if(upgrades_in_game,
                               [](const Upgrade& upgrade) {
                                   return upgrade.is_dead();
                               }
        ).begin(),
        upgrades_in_game.end()
    );

    healers_in_game.erase(
        std::ranges::remove_if(healers_in_game,
                            [](const Healer& healer) {
                                return healer.is_dead();
                            }
        ).begin(),
        healers_in_game.end()
    );
}

void Game::update_score_textures() {
    int current_level = GameAttributes::get_instance().game_level;
    double current_score = GameAttributes::get_instance().total_score;

    if (current_level != displayer_level) {
        SDL_DestroyTexture(level_texture);
        std::string level_string = std::format("Level: {}", GameAttributes::get_instance().game_level);
        SDL_Surface* level_surface = TTF_RenderText_Solid(Fonts::get_title(), level_string.c_str(), 0, {255, 255, 255, 255});
        level_texture = SDL_CreateTextureFromSurface(renderer, level_surface);
        SDL_DestroySurface(level_surface);
        displayer_level = current_level;
    }

    if (current_score != displayer_score) {
        SDL_DestroyTexture(score_texture);
        std::string score_string = std::format("Score: {}", std::trunc(GameAttributes::get_instance().total_score));
        SDL_Surface* score_surface = TTF_RenderText_Solid(Fonts::get_classic(), score_string.c_str(), 0, {255, 255, 255, 255});
        score_texture = SDL_CreateTextureFromSurface(renderer, score_surface);
        SDL_DestroySurface(score_surface);
        displayer_score = current_score;
    }
}

void Game::draw_game_score() {
    float l_w, l_h, s_w, s_h;
    SDL_GetTextureSize(level_texture, &l_w, &l_h);
    SDL_GetTextureSize(score_texture, &s_w, &s_h);
    SDL_FRect l_rect = {(window_width - l_w) / 2.0f, (window_height / 20.0f) - 40.0f, l_w, l_h};
    SDL_FRect s_rect = {(window_width - s_w) / 2.0f, (window_height / 20.0f) + 40.0f, s_w, s_h};

    SDL_RenderTexture(renderer, level_texture, nullptr, &l_rect);
    SDL_RenderTexture(renderer, score_texture, nullptr, &s_rect);
}

void Game::update(float delta_time, std::vector<GlobalEvent>& events) {
    if (!is_paused) {
        player->update(delta_time, game_event_queue);
        auto player_attributes = player->get_player_attributes();
        infobar->update(player_attributes.max_health, player_attributes.current_health, player_attributes.max_health_shield, player_attributes.current_health_shield);
        background->update(camera_x, camera_y);

        for (auto& player_shot : player_shots) {
            player_shot->update(delta_time);
        }
        for (auto& upgrade : upgrades_in_game) {
            upgrade.update(delta_time);
        }
        for (auto& healer : healers_in_game) {
            healer.update(delta_time);
        }
        for (auto& enemy : enemies) {
            enemy->update(delta_time, player->get_position());
        }
        for (auto& enemy_shot : enemies_shots) {
            enemy_shot->update(delta_time);
        }
        if (boss) {
            boss->update(delta_time, player->get_position());
        }

        if (GameAttributes::get_instance().total_score >= score_requirement_for_next_boss && !boss) {
            spawn_boss();
        }

        update_collisions(events);
        update_player_move(delta_time);
        update_timers(delta_time);
        update_clen();
        update_score_textures();
    }
    if (inventory) inventory->update(player->get_player_attributes(), player->get_current_weapon());
    if (total_bonus_menu) total_bonus_menu->update();

    process_game_events();
}

void Game::process_game_events() {
    for (const auto& event : game_event_queue) {
        switch (event.event_type) {
            case GameEventType::SPAWN_PLAYER_BULLET:
            case GameEventType::SPAWN_ENEMY_BULLET:
                spawn_shot(event);
                break;
            case GameEventType::PLAYER_SWAP_WEAPON:
                if (UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Weapon, event.weapon_type)->is_unlocked) {
                    player->set_current_weapon(event.weapon_type);
                }
                print_player_stats();
                break;
            case GameEventType::PLAYER_SWAP_ENGINE:
                if (UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Engine, event.engine_type)->is_unlocked) {
                    player->set_current_engine(event.engine_type);
                }
                print_player_stats();
                break;
            case GameEventType::PLAYER_SWAP_SHIELD:
                if (UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Shield, event.shield_type)->is_unlocked) {
                    player->set_current_shield(event.shield_type);
                }
                print_player_stats();
                break;
            case GameEventType::TOTAL_BONUS_CHANGED:
                is_paused = false;
                is_bonus_menu_open = false;
                total_bonus_menu = nullptr;
                print_game_stats();
                break;
            default:
                break;
        }
    }
    game_event_queue.clear();
}

void Game::handle_event(SDL_Event *event) {
    if (!is_paused && !is_bonus_menu_open && !is_inventory_open && event->key.key == SDLK_E) {
        is_inventory_open = true;
        is_paused = true;
        inventory = std::make_unique<Inventory>(renderer, window_width, window_height,
            player->get_player_attributes(), player->get_current_weapon());
        // обработка паузы
    }
    else if (is_inventory_open && (event->key.key == SDLK_ESCAPE || event->key.key == SDLK_E)) {
        is_inventory_open = false;
        is_paused = false;
        inventory = nullptr;
    }
    player->handle_event(event);
    hotbar->handle_event(event);
    if (inventory) inventory->handle_event(event, game_event_queue);
    if (total_bonus_menu) total_bonus_menu->handle_event(event, game_event_queue);
}

void Game::draw_game() {
    background->draw_background(camera_x, camera_y);
    player->draw_player(camera_x, camera_y);

    for (auto& player_shot : player_shots) {
        player_shot->draw_shot(camera_x, camera_y);
    }
    for (auto& upgrade : upgrades_in_game) {
        upgrade.draw_upgrade(camera_x, camera_y);
    }
    for (auto& healer : healers_in_game) {
        healer.draw_healer(camera_x, camera_y);
    }
    for (auto& enemy : enemies) {
        enemy->draw_enemy(camera_x, camera_y);
    }
    for (auto& enemy_shot : enemies_shots) {
        enemy_shot->draw_shot(camera_x, camera_y);
    }
    if (boss) {
        boss->draw_enemy(camera_x, camera_y);
    }

    draw_game_score();
    hotbar->draw_hot_bar(player->get_current_weapon());
    infobar->draw_info_bar(player->get_texture());
    if (inventory) {
        inventory->draw_inventory(player->get_texture(),
            player->get_current_weapon(), player->get_current_engine_type(), player->get_current_shield());
    }
    if (total_bonus_menu) total_bonus_menu->draw_bonus_menu();
}