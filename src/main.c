#include <SDL.h>
#include <stdio.h>
#include "audio.h"
#include "game.h"
#include "renderer.h"

static GameAction action_from_key(SDL_Keycode key, GameScreen screen) {
    if (screen == SCREEN_MUSIC) {
        if (key == SDLK_LEFT || key == SDLK_a || key == SDLK_q || key == SDLK_UP) return ACTION_MUSIC_PREV;
        if (key == SDLK_RIGHT || key == SDLK_d || key == SDLK_DOWN) return ACTION_MUSIC_NEXT;
        if (key == SDLK_RETURN || key == SDLK_SPACE) return ACTION_MUSIC_CONFIRM;
    }
    switch (key) {
        case SDLK_UP: case SDLK_w: case SDLK_z: return ACTION_UP;
        case SDLK_RIGHT: case SDLK_d: return ACTION_RIGHT;
        case SDLK_DOWN: case SDLK_s: return ACTION_DOWN;
        case SDLK_LEFT: case SDLK_a: case SDLK_q: return ACTION_LEFT;
        case SDLK_SPACE: case SDLK_RETURN:
            return screen == SCREEN_MENU ? ACTION_START :
                   screen == SCREEN_OVER ? ACTION_REPLAY : ACTION_RESUME;
        case SDLK_p: return screen == SCREEN_PAUSE ? ACTION_RESUME : ACTION_PAUSE;
        case SDLK_r: return ACTION_REPLAY;
        case SDLK_g: return ACTION_GNUPLOT;
        case SDLK_m: return ACTION_MATPLOTLIB;
        case SDLK_1: return ACTION_COLOR_1;
        case SDLK_2: return ACTION_COLOR_2;
        case SDLK_3: return ACTION_COLOR_3;
        case SDLK_4: return ACTION_COLOR_4;
        case SDLK_n: return ACTION_MUSIC_MENU;
        default: return ACTION_NONE;
    }
}

static void play_transition_sound(AudioSystem *audio, const Game *game,
                                  GameScreen old_screen, int old_score) {
    if (old_screen == SCREEN_PLAY && game->screen == SCREEN_PAUSE) {
        audio_play(audio, SOUND_PAUSE);
        return;
    }
    if (game->screen == SCREEN_OVER && old_screen != SCREEN_OVER) {
        audio_play(audio, game->won ? SOUND_WIN : SOUND_LOSE);
        return;
    }
    if ((old_screen == SCREEN_MENU || old_screen == SCREEN_OVER || old_screen == SCREEN_PAUSE) &&
        game->screen == SCREEN_PLAY) {
        audio_play(audio, SOUND_START);
        return;
    }
    if (game->score > old_score) {
        if (game->score / COLOR_UPGRADE_POINTS > old_score / COLOR_UPGRADE_POINTS)
            audio_play(audio, SOUND_UPGRADE);
        else if (game->score - old_score >= 20)
            audio_play(audio, SOUND_POWER);
        else audio_play(audio, SOUND_EAT);
    }
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;
    SDL_SetMainReady();
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_AUDIO) != 0) {
        fprintf(stderr, "SDL initialization failed: %s\n", SDL_GetError());
        return 1;
    }

    int fullscreen = 1;
    SDL_Window *window = SDL_CreateWindow("SNAKE - C / linked list", SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED, WINDOW_W, WINDOW_H,
                                          SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_FULLSCREEN_DESKTOP);
    if (!window) {
        fprintf(stderr, "Could not create window: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    if (!renderer) {
        fprintf(stderr, "Could not create renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    SDL_RenderSetLogicalSize(renderer, WINDOW_W, WINDOW_H);

    Game game;
    game_init(&game);
    AudioSystem audio;
    game.music_enabled = audio_init(&audio);

    int running = 1;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = 0;
            else if (event.type == SDL_KEYDOWN && !event.key.repeat) {
                SDL_Keycode key = event.key.keysym.sym;
                if (key == SDLK_F11) {
                    Uint32 mode = fullscreen ? 0u : (Uint32)SDL_WINDOW_FULLSCREEN_DESKTOP;
                    if (SDL_SetWindowFullscreen(window, mode) == 0) fullscreen = !fullscreen;
                    continue;
                }
                if (game.screen == SCREEN_MUSIC && (key == SDLK_ESCAPE || key == SDLK_BACKSPACE)) {
                    game_handle_action(&game, ACTION_MUSIC_CONFIRM, SDL_GetTicks());
                    continue;
                }
                if ((key == SDLK_ESCAPE || key == SDLK_x || key == SDLK_q) &&
                    (game.screen == SCREEN_MENU || game.screen == SCREEN_OVER)) {
                    running = 0;
                    continue;
                }
                if ((key == SDLK_ESCAPE || key == SDLK_x) &&
                    (game.screen == SCREEN_PLAY || game.screen == SCREEN_PAUSE)) {
                    GameScreen old_screen = game.screen;
                    int old_score = game.score;
                    game_handle_action(&game, ACTION_END, SDL_GetTicks());
                    play_transition_sound(&audio, &game, old_screen, old_score);
                    continue;
                }
                if (key == SDLK_m && game.screen != SCREEN_OVER) {
                    audio_toggle_music(&audio);
                    game.music_enabled = audio.music_enabled;
                    audio_play(&audio, SOUND_PAUSE);
                    continue;
                }
                GameScreen old_screen = game.screen;
                int old_score = game.score;
                int old_music_track = game.music_track;
                game_handle_action(&game, action_from_key(key, game.screen), SDL_GetTicks());
                if (game.music_track != old_music_track) audio_set_track(&audio, game.music_track);
                play_transition_sound(&audio, &game, old_screen, old_score);
            }
        }

        GameScreen old_screen = game.screen;
        int old_score = game.score;
        game_update(&game, SDL_GetTicks());
        play_transition_sound(&audio, &game, old_screen, old_score);
        renderer_draw(renderer, &game, SDL_GetTicks());
        SDL_Delay(8);
    }

    game_destroy(&game);
    audio_destroy(&audio);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
