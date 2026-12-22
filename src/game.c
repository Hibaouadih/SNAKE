#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "reports.h"

static void save_record(const Game *game) {
    FILE *file = fopen("snake_record.txt", "w");
    if (file) { fprintf(file, "%d\n", game->best_score); fclose(file); }
}

static void add_points(Game *game, int points, uint32_t now) {
    int old_upgrade = game->score / COLOR_UPGRADE_POINTS;
    game->score += points;
    if (game->score / COLOR_UPGRADE_POINTS > old_upgrade)
        game->upgrade_effect_until = now + 900u;
    if (game->score > game->best_score) {
        game->best_score = game->score;
        save_record(game);
    }
    if (game->score_count < MAX_SCORE_STEPS)
        game->score_steps[game->score_count++] = game->score;
}

static int spot_is_free(const Game *game, int x, int y) {
    if (snake_list_contains(&game->snake, x, y) || (x == game->food_x && y == game->food_y)) return 0;
    if (game->bonus_active && x == game->bonus_x && y == game->bonus_y) return 0;
    if (game->speed_boost.active && x == game->speed_boost.x && y == game->speed_boost.y) return 0;
    for (int i = 0; i < MAX_TRAPS; i++)
        if (game->traps[i].active && x == game->traps[i].x && y == game->traps[i].y) return 0;
    return 1;
}

static int random_free_cell(const Game *game, int *x, int *y) {
    for (int attempt = 0; attempt < BOARD_W * BOARD_H * 2; attempt++) {
        int candidate_x = rand() % BOARD_W;
        int candidate_y = rand() % BOARD_H;
        if (spot_is_free(game, candidate_x, candidate_y)) {
            *x = candidate_x;
            *y = candidate_y;
            return 1;
        }
    }
    return 0;
}

static void place_food(Game *game) {
    if (!random_free_cell(game, &game->food_x, &game->food_y))
        game->food_x = game->food_y = -1;
}

static void place_golden_fruit(Game *game, uint32_t now) {
    if (!random_free_cell(game, &game->bonus_x, &game->bonus_y)) return;
    game->bonus_active = 1;
    game->bonus_expires = now + GOLDEN_FRUIT_LIFETIME_MS;
}

static void spawn_trap(Game *game, uint32_t now) {
    for (int i = 0; i < MAX_TRAPS; i++) {
        if (!game->traps[i].active && random_free_cell(game, &game->traps[i].x, &game->traps[i].y)) {
            game->traps[i].active = 1;
            game->traps[i].expires_at = now + TRAP_LIFETIME_MS;
            return;
        }
    }
}

static void update_timed_objects(Game *game, uint32_t now) {
    if (game->bonus_active && now >= game->bonus_expires) game->bonus_active = 0;
    if (game->speed_boost.active && now >= game->speed_boost.expires_at) game->speed_boost.active = 0;
    if (game->boost_effect_active && now >= game->boost_effect_expires) game->boost_effect_active = 0;
    for (int i = 0; i < MAX_TRAPS; i++)
        if (game->traps[i].active && now >= game->traps[i].expires_at) game->traps[i].active = 0;

    if (now >= game->next_trap_spawn) {
        spawn_trap(game, now);
        game->next_trap_spawn = now + TRAP_INTERVAL_MS;
    }
    if (!game->speed_boost.active && now >= game->next_boost_spawn) {
        if (random_free_cell(game, &game->speed_boost.x, &game->speed_boost.y)) {
            game->speed_boost.active = 1;
            game->speed_boost.expires_at = now + BOOST_ITEM_LIFETIME_MS;
        }
        game->next_boost_spawn = now + BOOST_INTERVAL_MS;
    }
}

static int is_opposite(Direction a, Direction b) {
    return (a == DIR_UP && b == DIR_DOWN) || (a == DIR_DOWN && b == DIR_UP) ||
           (a == DIR_LEFT && b == DIR_RIGHT) || (a == DIR_RIGHT && b == DIR_LEFT);
}

static void change_direction(Game *game, Direction wanted) {
    if (game->turn_pending || wanted == game->direction) return;
    if (!is_opposite(game->direction, wanted)) {
        game->direction = wanted;
        game->turn_pending = 1;
    }
}

void game_init(Game *game) {
    memset(game, 0, sizeof(*game));
    snake_list_init(&game->snake);
    game->screen = SCREEN_MENU;
    game->direction = DIR_RIGHT;
    game->base_palette = 0;
    game->music_enabled = 1;
    FILE *file = fopen("snake_record.txt", "r");
    if (file) { (void)fscanf(file, "%d", &game->best_score); fclose(file); }
    reports_load_game_count(game);
}

void game_start(Game *game, uint32_t now) {
    snake_list_clear(&game->snake);
    game->direction = DIR_RIGHT;
    game->turn_pending = 0;
    game->score = 0;
    game->apples_eaten = 0;
    game->bonus_active = 0;
    game->bonus_expires = 0;
    game->speed_boost.active = 0;
    game->boost_effect_active = 0;
    memset(game->traps, 0, sizeof(game->traps));
    game->next_trap_spawn = now + 3500u;
    game->next_boost_spawn = now + 5500u;
    game->round_recorded = 0;
    game->matplotlib_missing = 0;
    game->won = 0;
    game->effect_kind = 0;
    game->effect_expires = 0;
    game->upgrade_effect_until = 0;
    game->death_effect_until = 0;
    game->score_count = 1;
    game->score_steps[0] = 0;

    int start_x = BOARD_W / 2 - START_LENGTH / 2;
    int start_y = BOARD_H / 2;
    for (int i = 0; i < START_LENGTH; i++) {
        if (!snake_list_push_head(&game->snake, start_x + i, start_y)) {
            game->screen = SCREEN_OVER;
            return;
        }
    }
    place_food(game);
    game->screen = SCREEN_PLAY;
    game->last_tick = now;
}

static void finish_round(Game *game, uint32_t now, int dramatic) {
    game->screen = SCREEN_OVER;
    if (dramatic || game->won) game->death_effect_until = now + 750u;
    reports_finish_round(game);
}

static void resume_game(Game *game, uint32_t now) {
    uint32_t paused_for = now - game->pause_started;
    if (game->bonus_active) game->bonus_expires += paused_for;
    if (game->speed_boost.active) game->speed_boost.expires_at += paused_for;
    if (game->boost_effect_active) game->boost_effect_expires += paused_for;
    if (game->next_trap_spawn) game->next_trap_spawn += paused_for;
    if (game->next_boost_spawn) game->next_boost_spawn += paused_for;
    for (int i = 0; i < MAX_TRAPS; i++)
        if (game->traps[i].active) game->traps[i].expires_at += paused_for;
    game->last_tick = now;
    game->screen = SCREEN_PLAY;
}

void game_handle_action(Game *game, GameAction action, uint32_t now) {
    switch (game->screen) {
        case SCREEN_MENU:
            if (action == ACTION_START) game_start(game, now);
            else if (action >= ACTION_COLOR_1 && action <= ACTION_COLOR_4)
                game->base_palette = (int)(action - ACTION_COLOR_1);
            else if (action == ACTION_MUSIC_MENU) {
                game->music_return_screen = SCREEN_MENU;
                game->screen = SCREEN_MUSIC;
            }
            break;
        case SCREEN_MUSIC:
            if (action == ACTION_MUSIC_PREV)
                game->music_track = (game->music_track + 2) % 3;
            else if (action == ACTION_MUSIC_NEXT)
                game->music_track = (game->music_track + 1) % 3;
            else if (action == ACTION_MUSIC_CONFIRM) {
                game->screen = game->music_return_screen;
                if (game->screen == SCREEN_PLAY) game->last_tick = now;
            }
            break;
        case SCREEN_PLAY:
            switch (action) {
                case ACTION_UP: change_direction(game, DIR_UP); break;
                case ACTION_RIGHT: change_direction(game, DIR_RIGHT); break;
                case ACTION_DOWN: change_direction(game, DIR_DOWN); break;
                case ACTION_LEFT: change_direction(game, DIR_LEFT); break;
                case ACTION_PAUSE:
                    game->pause_started = now;
                    game->screen = SCREEN_PAUSE;
                    break;
                case ACTION_END: finish_round(game, now, 0); break;
                case ACTION_MUSIC_MENU:
                    game->music_return_screen = SCREEN_PLAY;
                    game->screen = SCREEN_MUSIC;
                    game->last_tick = now;
                    break;
                default: break;
            }
            break;
        case SCREEN_PAUSE:
            if (action == ACTION_RESUME) resume_game(game, now);
            else if (action == ACTION_END) finish_round(game, now, 0);
            else if (action == ACTION_MUSIC_MENU) {
                game->music_return_screen = SCREEN_PAUSE;
                game->screen = SCREEN_MUSIC;
            }
            break;
        case SCREEN_OVER:
            if (action == ACTION_REPLAY) game_start(game, now);
            else if (action == ACTION_GNUPLOT) reports_open_gnuplot(game);
            else if (action == ACTION_MATPLOTLIB && !reports_open_matplotlib(game))
                game->matplotlib_missing = 1;
            break;
    }
}

int game_tick_interval(const Game *game) {
    int interval = START_TICK_MS - (game->score / 10) * 5;
    if (interval < MIN_TICK_MS) interval = MIN_TICK_MS;
    if (game->boost_effect_active) interval = (interval * 68) / 100;
    return interval;
}

void game_update(Game *game, uint32_t now) {
    if (game->screen != SCREEN_PLAY) return;
    update_timed_objects(game, now);
    if (now - game->last_tick < (uint32_t)game_tick_interval(game)) return;
    game->last_tick = now;
    game->turn_pending = 0;

    int x = game->snake.head->x;
    int y = game->snake.head->y;
    if (game->direction == DIR_UP) y++;
    else if (game->direction == DIR_RIGHT) x++;
    else if (game->direction == DIR_DOWN) y--;
    else x--;

    /* Crossing a border wraps the head to the opposite side. */
    if (x < 0) x = BOARD_W - 1;
    else if (x >= BOARD_W) x = 0;
    if (y < 0) y = BOARD_H - 1;
    else if (y >= BOARD_H) y = 0;

    for (int i = 0; i < MAX_TRAPS; i++) {
        if (game->traps[i].active && x == game->traps[i].x && y == game->traps[i].y) {
            finish_round(game, now, 1);
            return;
        }
    }

    int eating = x == game->food_x && y == game->food_y;
    int taking_bonus = game->bonus_active && x == game->bonus_x && y == game->bonus_y;
    int taking_boost = game->speed_boost.active && x == game->speed_boost.x && y == game->speed_boost.y;
    int growing = eating || taking_bonus;
    for (SnakeSegment *part = game->snake.head; part; part = part->next) {
        if (part->x == x && part->y == y && (growing || part != game->snake.tail)) {
            finish_round(game, now, 1);
            return;
        }
    }

    if (!snake_list_push_head(&game->snake, x, y)) {
        finish_round(game, now, 1);
        return;
    }
    if (eating) {
        game->apples_eaten++;
        add_points(game, 10, now);
        game->effect_kind = 1;
        game->effect_x = x; game->effect_y = y;
        game->effect_started = now; game->effect_expires = now + 360u;
        place_food(game);
        if (game->apples_eaten % 5 == 0) place_golden_fruit(game, now);
    }
    if (taking_bonus) {
        game->bonus_active = 0;
        add_points(game, 30, now);
        game->effect_kind = 2;
        game->effect_x = x; game->effect_y = y;
        game->effect_started = now; game->effect_expires = now + 420u;
    }
    if (taking_boost) {
        game->speed_boost.active = 0;
        game->boost_effect_active = 1;
        game->boost_effect_expires = now + BOOST_EFFECT_MS;
        add_points(game, 20, now);
        game->effect_kind = 3;
        game->effect_x = x; game->effect_y = y;
        game->effect_started = now; game->effect_expires = now + 420u;
    }
    if (!growing) snake_list_pop_tail(&game->snake);

    if (game->snake.length >= BOARD_W * BOARD_H) {
        game->won = 1;
        finish_round(game, now, 0);
    }
}

void game_destroy(Game *game) {
    if (game->score_count > 0) reports_finish_round(game);
    snake_list_clear(&game->snake);
}
