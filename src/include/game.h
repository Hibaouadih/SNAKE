#ifndef GAME_H
#define GAME_H

#include <stdint.h>
#include "config.h"
#include "snake_list.h"

typedef enum { DIR_UP, DIR_RIGHT, DIR_DOWN, DIR_LEFT } Direction;
typedef enum { SCREEN_MENU, SCREEN_PLAY, SCREEN_PAUSE, SCREEN_OVER, SCREEN_MUSIC } GameScreen;
typedef enum {
    ACTION_NONE,
    ACTION_UP,
    ACTION_RIGHT,
    ACTION_DOWN,
    ACTION_LEFT,
    ACTION_START,
    ACTION_PAUSE,
    ACTION_RESUME,
    ACTION_END,
    ACTION_REPLAY,
    ACTION_GNUPLOT,
    ACTION_MATPLOTLIB,
    ACTION_COLOR_1,
    ACTION_COLOR_2,
    ACTION_COLOR_3,
    ACTION_COLOR_4,
    ACTION_MUSIC_MENU,
    ACTION_MUSIC_PREV,
    ACTION_MUSIC_NEXT,
    ACTION_MUSIC_CONFIRM
} GameAction;

typedef struct {
    int x;
    int y;
    int active;
    uint32_t expires_at;
} TimedObject;

typedef struct {
    SnakeList snake;
    int food_x, food_y;
    int bonus_x, bonus_y;
    int bonus_active;
    int apples_eaten;
    uint32_t bonus_expires;
    TimedObject traps[MAX_TRAPS];
    TimedObject speed_boost;
    uint32_t next_trap_spawn;
    uint32_t next_boost_spawn;
    uint32_t boost_effect_expires;
    uint32_t pause_started;
    int boost_effect_active;
    int score;
    int best_score;
    int score_steps[MAX_SCORE_STEPS];
    int score_count;
    int games_played;
    int round_recorded;
    int matplotlib_missing;
    int won;
    int base_palette;
    int music_enabled;
    int music_track;
    GameScreen music_return_screen;
    int effect_kind;
    int effect_x, effect_y;
    uint32_t effect_started, effect_expires;
    uint32_t upgrade_effect_until;
    uint32_t death_effect_until;
    Direction direction;
    int turn_pending;
    GameScreen screen;
    uint32_t last_tick;
} Game;

void game_init(Game *game);
void game_start(Game *game, uint32_t now);
void game_handle_action(Game *game, GameAction action, uint32_t now);
void game_update(Game *game, uint32_t now);
void game_destroy(Game *game);
int game_tick_interval(const Game *game);

#endif
