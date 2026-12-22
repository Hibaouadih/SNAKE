#ifndef AUDIO_H
#define AUDIO_H

typedef struct AudioSystem AudioSystem;
typedef enum {
    SOUND_START,
    SOUND_EAT,
    SOUND_POWER,
    SOUND_UPGRADE,
    SOUND_PAUSE,
    SOUND_LOSE,
    SOUND_WIN
} SoundEffect;

struct AudioSystem {
    unsigned int device;
    int sample_rate;
    int music_enabled;
    int music_track;
    float *taarida_samples;
    unsigned int taarida_sample_count;
    unsigned int taarida_sample_cursor;
    double music_phase;
    unsigned long music_sample;
    double effect_phase;
    int effect_samples_left;
    int effect_samples_total;
    float effect_frequency;
    float effect_end_frequency;
};

int audio_init(AudioSystem *audio);
void audio_destroy(AudioSystem *audio);
void audio_toggle_music(AudioSystem *audio);
void audio_set_track(AudioSystem *audio, int track);
void audio_play(AudioSystem *audio, SoundEffect effect);

#endif
