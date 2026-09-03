//
// Created by unrob on 02.09.2026.
//

#ifndef SPACE_ADVENTURE_MUSICMANAGER_H
#define SPACE_ADVENTURE_MUSICMANAGER_H

#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <string>
#include <array>
#include <iostream>
#include "../GlobalEvent.h"

class MusicManager {
private:
    MIX_Mixer *mixer = nullptr;
    MIX_Track *current_track = nullptr;
    MIX_Track *fading_track = nullptr;

    std::array<MIX_Audio* , 3> game_audio{};
    MIX_Audio *menu_audio = nullptr;

    bool current_game_state = false;
    float crossfade_duration = 2.0f;
    float fade_timer = 0.0f;
    bool is_fading = false;
    float max_volume = 1.0f;

    void manage_track(bool is_game);

public:
    MusicManager(MIX_Mixer *application_mixer, bool is_game);
    ~MusicManager();

    void update(float delta_time, bool is_game, float total_volume_coefficient);

    void pause() { if (current_track) MIX_PauseTrack(current_track); }
    void resume() { if (current_track) MIX_ResumeTrack(current_track); }
    void stop() { if (current_track) MIX_StopTrack(current_track, 0); }
    void set_volume(float volume) { if (current_track) MIX_SetTrackGain(current_track, volume); }
    bool is_playing() const { return current_track ? MIX_TrackPlaying(current_track) : false; }
};


#endif //SPACE_ADVENTURE_MUSICMANAGER_H