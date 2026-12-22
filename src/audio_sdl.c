#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <SDL.h>
#include "audio.h"

#define TAU 6.2831853071795864769

static void audio_callback(void *userdata, Uint8 *stream, int length) {
    AudioSystem *audio = userdata;
    float *samples = (float *)stream;
    int count = length / (int)sizeof(float);
    static const float melody[] = {
        261.63f, 329.63f, 392.00f, 329.63f, 293.66f, 349.23f, 440.00f, 349.23f,
        261.63f, 329.63f, 392.00f, 523.25f, 440.00f, 392.00f, 329.63f, 293.66f
    };
    static const float arcade[] = {
        523.25f, 659.25f, 783.99f, 1046.50f, 783.99f, 659.25f, 587.33f, 783.99f,
        698.46f, 880.00f, 1046.50f, 880.00f, 783.99f, 659.25f, 587.33f, 523.25f
    };
    static const float taarida[] = {
        293.66f, 349.23f, 392.00f, 440.00f, 392.00f, 349.23f, 293.66f, 261.63f,
        293.66f, 349.23f, 392.00f, 523.25f, 440.00f, 392.00f, 349.23f, 293.66f
    };
    const unsigned long samples_per_note = (unsigned long)(audio->sample_rate * (audio->music_track == 1 ? 0.14 : 0.20));
    const unsigned long beat_samples = (unsigned long)(audio->sample_rate * 0.30);

    for (int i = 0; i < count; i++) {
        float mixed = 0.0f;
        if (audio->music_enabled && samples_per_note > 0) {
            unsigned long step = (audio->music_sample / samples_per_note) % 16u;
            const float *notes = audio->music_track == 1 ? arcade : audio->music_track == 2 ? taarida : melody;
            if (audio->music_track == 2 && audio->taarida_samples && audio->taarida_sample_count) {
                mixed += audio->taarida_samples[audio->taarida_sample_cursor] * 0.82f;
                audio->taarida_sample_cursor++;
                if (audio->taarida_sample_cursor >= audio->taarida_sample_count)
                    audio->taarida_sample_cursor = 0;
            } else {
                double phase = audio->music_phase;
                mixed += (float)sin(phase * TAU) * (audio->music_track == 2 ? 0.028f : 0.07f);
                audio->music_phase += notes[step] / audio->sample_rate;
                if (audio->music_phase >= 1.0) audio->music_phase -= 1.0;
            }
            if (audio->music_track == 2 && !audio->taarida_samples && beat_samples > 0) {
                unsigned long beat = (audio->music_sample / beat_samples) % 8u;
                unsigned long within_beat = audio->music_sample % beat_samples;
                if ((beat == 0 || beat == 4) && within_beat < (unsigned long)(audio->sample_rate * 0.11)) {
                    float envelope = 1.0f - (float)within_beat / (audio->sample_rate * 0.11f);
                    float kick_hz = 105.0f - 48.0f * (1.0f - envelope);
                    mixed += (float)sin((double)within_beat * kick_hz * TAU / audio->sample_rate) * envelope * 0.40f;
                }
                if ((beat == 2 || beat == 6 || beat == 7) && within_beat < (unsigned long)(audio->sample_rate * 0.075)) {
                    uint32_t noise = (uint32_t)(audio->music_sample * 1664525u + 1013904223u);
                    float hiss = ((float)(noise >> 8) / 8388608.0f) - 1.0f;
                    float envelope = 1.0f - (float)within_beat / (audio->sample_rate * 0.075f);
                    float tap_hz = beat == 7 ? 1480.0f : 1120.0f;
                    float tap = (float)sin((double)within_beat * tap_hz * TAU / audio->sample_rate);
                    mixed += hiss * envelope * 0.18f + tap * envelope * 0.28f;
                }
            }
            audio->music_sample++;
        }
        if (audio->effect_samples_left > 0) {
            float progress = 1.0f - (float)audio->effect_samples_left / (float)audio->effect_samples_total;
            float frequency = audio->effect_frequency + (audio->effect_end_frequency - audio->effect_frequency) * progress;
            float envelope = (float)audio->effect_samples_left / (float)audio->effect_samples_total;
            mixed += (float)sin(audio->effect_phase * TAU) * 0.32f * envelope;
            audio->effect_phase += frequency / audio->sample_rate;
            if (audio->effect_phase >= 1.0) audio->effect_phase -= 1.0;
            audio->effect_samples_left--;
        }
        if (mixed > 0.9f) mixed = 0.9f;
        if (mixed < -0.9f) mixed = -0.9f;
        samples[i] = mixed;
    }
}

int audio_init(AudioSystem *audio) {
    memset(audio, 0, sizeof(*audio));
    SDL_AudioSpec desired;
    SDL_zero(desired);
    desired.freq = 44100;
    desired.format = AUDIO_F32SYS;
    desired.channels = 1;
    desired.samples = 512;
    desired.callback = audio_callback;
    desired.userdata = audio;
    SDL_AudioSpec obtained;
    audio->device = SDL_OpenAudioDevice(NULL, 0, &desired, &obtained, 0);
    if (!audio->device) return 0;
    audio->sample_rate = obtained.freq;
    audio->music_enabled = 1;
    SDL_AudioSpec source_spec;
    Uint8 *source_buffer = NULL;
    Uint32 source_length = 0;
    if (SDL_LoadWAV("assets/taarida55.wav", &source_spec, &source_buffer, &source_length)) {
        SDL_AudioCVT converter;
        int needed = SDL_BuildAudioCVT(&converter, source_spec.format, source_spec.channels,
                                      source_spec.freq, AUDIO_F32SYS, 1, audio->sample_rate);
        if (needed >= 0) {
            size_t capacity = (size_t)source_length * (size_t)(needed ? converter.len_mult : 1);
            Uint8 *converted = (Uint8 *)SDL_malloc(capacity);
            if (converted) {
                memcpy(converted, source_buffer, source_length);
                if (needed) {
                    converter.buf = converted;
                    converter.len = (int)source_length;
                    if (SDL_ConvertAudio(&converter) == 0) {
                        audio->taarida_samples = (float *)converted;
                        audio->taarida_sample_count = (unsigned int)(converter.len_cvt / (int)sizeof(float));
                    } else SDL_free(converted);
                } else {
                    audio->taarida_samples = (float *)converted;
                    audio->taarida_sample_count = source_length / (unsigned int)sizeof(float);
                }
            }
        }
        SDL_FreeWAV(source_buffer);
    }
    SDL_PauseAudioDevice(audio->device, 0);
    return 1;
}

void audio_destroy(AudioSystem *audio) {
    if (audio->device) SDL_CloseAudioDevice(audio->device);
    if (audio->taarida_samples) SDL_free(audio->taarida_samples);
    audio->device = 0;
    audio->taarida_samples = NULL;
    audio->taarida_sample_count = 0;
}

void audio_toggle_music(AudioSystem *audio) {
    if (!audio->device) return;
    SDL_LockAudioDevice(audio->device);
    audio->music_enabled = !audio->music_enabled;
    SDL_UnlockAudioDevice(audio->device);
}

void audio_set_track(AudioSystem *audio, int track) {
    if (!audio->device) return;
    SDL_LockAudioDevice(audio->device);
    audio->music_track = track % 3;
    if (audio->music_track < 0) audio->music_track += 3;
    audio->music_sample = 0;
    audio->music_phase = 0.0;
    audio->taarida_sample_cursor = 0;
    SDL_UnlockAudioDevice(audio->device);
}

void audio_play(AudioSystem *audio, SoundEffect effect) {
    if (!audio->device) return;
    float start = 440.0f, end = 660.0f;
    int duration_ms = 150;
    switch (effect) {
        case SOUND_START:   start = 440.0f; end = 660.0f; duration_ms = 220; break;
        case SOUND_EAT:     start = 660.0f; end = 880.0f; duration_ms = 110; break;
        case SOUND_POWER:   start = 520.0f; end = 1040.0f; duration_ms = 240; break;
        case SOUND_UPGRADE: start = 440.0f; end = 1320.0f; duration_ms = 420; break;
        case SOUND_PAUSE:   start = 550.0f; end = 420.0f; duration_ms = 160; break;
        case SOUND_LOSE:    start = 480.0f; end = 110.0f; duration_ms = 520; break;
        case SOUND_WIN:     start = 600.0f; end = 1200.0f; duration_ms = 520; break;
    }
    SDL_LockAudioDevice(audio->device);
    audio->effect_frequency = start;
    audio->effect_end_frequency = end;
    audio->effect_samples_total = audio->sample_rate * duration_ms / 1000;
    audio->effect_samples_left = audio->effect_samples_total;
    audio->effect_phase = 0.0;
    SDL_UnlockAudioDevice(audio->device);
}
