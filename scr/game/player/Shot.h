//
// Created by unrob on 11.07.2026.
//

#ifndef SPACE_ADVENTURE_SHOT_H
#define SPACE_ADVENTURE_SHOT_H
#include <SDL3/SDL_render.h>
#include <string>

// Shot.h
class Shot {
protected:
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* shot_texture = nullptr;
    SDL_FRect shot_position;
    float shot_texture_width;
    float shot_texture_height;
    double shot_angle;
    int total_frame;
    int current_frame = 0;
    float frame_duration = 0.3f;
    float timer = 0.0f;

    float speed;
    float damage;
    double velocity_x = 0.0;
    double velocity_y = 0.0;
    float life_time = 7.0f;
    bool is_shot_dead = false;

    void init_shot(const SDL_FRect& player_position, const char* file_path);

public:
    Shot(SDL_Renderer *renderer, const SDL_FRect& player_position, double degrees,
         const char* file_path, float width, float height, float total_frame,
         float speed, float damage);
    virtual ~Shot();

    void update(float delta_time);
    void draw_shot(float camera_x, float camera_y);

    SDL_FRect get_position() const { return shot_position; }
    float get_texture_radius() const { return ((shot_position.h + shot_position.w) / 4.0f) * 0.7f; }
    SDL_FPoint get_texture_center() const { return SDL_FPoint{ shot_position.x + (shot_position.w / 2.0f), shot_position.y + (shot_position.h / 2.0f) }; }

    bool is_dead() const { return is_shot_dead; }
    void destroy() { is_shot_dead = true; };
    float get_damage() const { return damage; }
};


class BasicShot : public Shot {
public:
    BasicShot(SDL_Renderer* renderer, const SDL_FRect& player_position, double degrees, const char* file_path);
};

class PlasmaShot : public Shot {
public:
    PlasmaShot(SDL_Renderer* renderer, const SDL_FRect& player_position, double degrees, const char* file_path);
};

class RocketShot : public Shot {
public:
    RocketShot(SDL_Renderer* renderer, const SDL_FRect& player_position, double degrees, const char* file_path);
};

class LaserShot : public Shot {
public:
    LaserShot(SDL_Renderer* renderer, const SDL_FRect& player_position, double degrees, const char* file_path);
};


#endif //SPACE_ADVENTURE_SHOT_H