//
// Created by unrob on 02.09.2026.
//

#include "MusicManager.h"

#include <algorithm>
#include <random>

MusicManager::MusicManager(MIX_Mixer *application_mixer, bool is_game) : mixer(application_mixer) {
    game_audio[0] = MIX_LoadAudio(mixer, "../assets/sounds/music/game_1.mp3", false);
    game_audio[1] = MIX_LoadAudio(mixer, "../assets/sounds/music/game_2.mp3", false);
    game_audio[2] = MIX_LoadAudio(mixer, "../assets/sounds/music/game_3.mp3", false);

    for (auto& audio : game_audio) {
        if (!audio) std::cout << "Audio error: " << SDL_GetError() << std::endl;
    }

    menu_audio = MIX_LoadAudio(mixer, "../assets/sounds/music/menu_music.mp3", false);
    if (!menu_audio) std::cout << "Audio error: " << SDL_GetError() << std::endl;

    current_game_state = !is_game;
    current_track = MIX_CreateTrack(mixer);
    fading_track = MIX_CreateTrack(mixer);
    manage_track(is_game);
}

MusicManager::~MusicManager() {
    if (current_track) MIX_DestroyTrack(current_track);
    if (fading_track) MIX_DestroyTrack(fading_track);
}

int MusicManager::generate_random_index() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib(0, 2);
    return distrib(gen);
}

void MusicManager::manage_track(bool is_game) {
    if (current_game_state == is_game) return;

    current_game_state = is_game;
    std::swap(fading_track, current_track);
    MIX_SetTrackAudio(current_track, current_game_state ? game_audio[generate_random_index()] : menu_audio);

    SDL_PropertiesID props = MIX_GetTrackProperties(current_track);
    SDL_SetNumberProperty(props, MIX_PROP_PLAY_LOOPS_NUMBER, -1);
    MIX_SetTrackGain(current_track, 0.0f);
    MIX_PlayTrack(current_track, 0);
    is_fading = true;
    fade_timer = 0.0f;
}

void MusicManager::update(float delta_time, bool is_game, float total_volume_coefficient) {
    manage_track(is_game);

    if (!is_fading) {
        float volume_in = max_volume * total_volume_coefficient;
        if (current_track) {
            MIX_SetTrackGain(current_track, volume_in);
        }
        return;
    }

    fade_timer += delta_time;
    float progress = fade_timer / crossfade_duration;
    if (progress > 1.0f) progress = 1.0f;

    float volume_out = (max_volume * (1.0f - progress)) * total_volume_coefficient;
    float volume_in = (max_volume * progress) * total_volume_coefficient;

    if (fading_track) MIX_SetTrackGain(fading_track, volume_out);
    if (current_track) MIX_SetTrackGain(current_track, volume_in);

    if (progress >= 1.0f) {
        is_fading = false;
        fade_timer = 0.0f;
        if (fading_track) {
            MIX_StopTrack(fading_track, 0);
        }
    }
}