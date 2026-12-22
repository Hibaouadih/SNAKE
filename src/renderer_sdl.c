#include <stdio.h>
#include <string.h>
#include <math.h>
#include "renderer.h"

#define FONT_ROWS 7

typedef struct { Uint8 r, g, b, a; } Color;

static const Color BG       = {  7,  15,  29, 255};
static const Color PANEL    = { 15,  28,  47, 255};
static const Color BOARD_A  = { 17,  34,  55, 255};
static const Color BOARD_B  = { 19,  38,  61, 255};
static const Color GRID     = { 31,  52,  75, 255};
static const Color TEXT     = {226, 235, 246, 255};
static const Color MUTED    = {132, 153, 178, 255};
static const Color PINK     = {251, 113, 133, 255};
static const Color GOLD     = {250, 204,  21, 255};
static const Color DANGER   = {239,  68,  68, 255};
static const Color ELECTRIC = { 56, 189, 248, 255};
static const Color WHITE    = {248, 250, 252, 255};
static const Color BASE_BODY[] = {
    {20,184,166,255}, {14,165,233,255}, {249,115,22,255}, {236,72,153,255}
};
static const Color BASE_HEAD[] = {
    {163,230,53,255}, {103,232,249,255}, {253,224,71,255}, {251,113,133,255}
};
static const Color PREMIUM_BODY[] = {
    {99,102,241,255}, {6,182,212,255}, {234,88,12,255}, {219,39,119,255}, {147,51,234,255}, {37,99,235,255}
};
static const Color PREMIUM_HEAD[] = {
    {196,181,253,255}, {165,243,252,255}, {254,215,170,255}, {251,207,232,255}, {233,213,255,255}, {191,219,254,255}
};
static const char *BASE_NAMES[] = {"MINT", "OCEAN", "SUNSET", "BERRY"};

static const unsigned char FONT[128][FONT_ROWS] = {
    ['A']={14,17,17,31,17,17,17}, ['B']={30,17,17,30,17,17,30}, ['C']={14,17,16,16,16,17,14},
    ['D']={30,17,17,17,17,17,30}, ['E']={31,16,16,30,16,16,31}, ['F']={31,16,16,30,16,16,16},
    ['G']={14,17,16,23,17,17,15}, ['H']={17,17,17,31,17,17,17}, ['I']={14,4,4,4,4,4,14},
    ['J']={7,2,2,2,18,18,12}, ['K']={17,18,20,24,20,18,17}, ['L']={16,16,16,16,16,16,31},
    ['M']={17,27,21,21,17,17,17}, ['N']={17,25,25,21,19,19,17}, ['O']={14,17,17,17,17,17,14},
    ['P']={30,17,17,30,16,16,16}, ['Q']={14,17,17,17,21,18,13}, ['R']={30,17,17,30,20,18,17},
    ['S']={15,16,16,14,1,1,30}, ['T']={31,4,4,4,4,4,4}, ['U']={17,17,17,17,17,17,14},
    ['V']={17,17,17,17,17,10,4}, ['W']={17,17,17,21,21,21,10}, ['X']={17,17,10,4,10,17,17},
    ['Y']={17,17,10,4,4,4,4}, ['Z']={31,1,2,4,8,16,31},
    ['0']={14,17,19,21,25,17,14}, ['1']={4,12,4,4,4,4,14}, ['2']={14,17,1,2,4,8,31},
    ['3']={30,1,1,14,1,1,30}, ['4']={2,6,10,18,31,2,2}, ['5']={31,16,16,30,1,1,30},
    ['6']={14,16,16,30,17,17,14}, ['7']={31,1,2,4,8,8,8}, ['8']={14,17,17,14,17,17,14},
    ['9']={14,17,17,15,1,1,14}, [' ']={0,0,0,0,0,0,0}, [':']={0,4,4,0,4,4,0},
    ['-']={0,0,0,31,0,0,0}, ['/']={1,2,2,4,8,8,16}, ['.']={0,0,0,0,0,12,12},
    ['!']={4,4,4,4,4,0,4}, ['+']={0,4,4,31,4,4,0}, ['?']={14,17,1,2,4,0,4}
};

static SDL_Renderer *target;

static void set_color(Color color) {
    SDL_SetRenderDrawColor(target, color.r, color.g, color.b, color.a);
}

static void fill_rect(int x, int y, int w, int h, Color color) {
    SDL_Rect rect = {x, y, w, h};
    set_color(color);
    SDL_RenderFillRect(target, &rect);
}

static int text_width(const char *text, int scale) {
    return (int)strlen(text) * 6 * scale - scale;
}

static void draw_text(int x, int y, const char *text, int scale, Color color) {
    set_color(color);
    for (size_t i = 0; text[i]; i++) {
        unsigned char c = (unsigned char)text[i];
        if (c >= 'a' && c <= 'z') c = (unsigned char)(c - 'a' + 'A');
        if (c >= 128) continue;
        for (int row = 0; row < FONT_ROWS; row++) {
            for (int col = 0; col < 5; col++) {
                if (FONT[c][row] & (1u << (4 - col))) {
                    SDL_Rect pixel = {x + (int)i * 6 * scale + col * scale, y + row * scale, scale, scale};
                    SDL_RenderFillRect(target, &pixel);
                }
            }
        }
    }
}

static void draw_centered(int y, const char *text, int scale, Color color) {
    draw_text((WINDOW_W - text_width(text, scale)) / 2, y, text, scale, color);
}

static void draw_panel(int x, int y, int w, int h, Color color) {
    fill_rect(x, y, w, h, color);
    fill_rect(x, y, w, 2, GRID);
}

static void fill_circle(int cx, int cy, int radius, Color color) {
    set_color(color);
    for (int dy = -radius; dy <= radius; dy++) {
        int dx = (int)sqrt((double)(radius * radius - dy * dy));
        SDL_RenderDrawLine(target, cx - dx, cy + dy, cx + dx, cy + dy);
    }
}

static void draw_circle(int cx, int cy, int radius, Color color) {
    set_color(color);
    int x = radius, y = 0, error = 1 - radius;
    while (x >= y) {
        SDL_RenderDrawPoint(target, cx + x, cy + y); SDL_RenderDrawPoint(target, cx + y, cy + x);
        SDL_RenderDrawPoint(target, cx - y, cy + x); SDL_RenderDrawPoint(target, cx - x, cy + y);
        SDL_RenderDrawPoint(target, cx - x, cy - y); SDL_RenderDrawPoint(target, cx - y, cy - x);
        SDL_RenderDrawPoint(target, cx + y, cy - x); SDL_RenderDrawPoint(target, cx + x, cy - y);
        y++;
        if (error < 0) error += 2 * y + 1;
        else { x--; error += 2 * (y - x) + 1; }
    }
}

static int premium_palette(const Game *game) {
    if (game->score < COLOR_UPGRADE_POINTS) return -1;
    return ((game->score / COLOR_UPGRADE_POINTS) - 1) % 6;
}

static Color snake_body_color(const Game *game) {
    int premium = premium_palette(game);
    return premium < 0 ? BASE_BODY[game->base_palette % 4] : PREMIUM_BODY[premium];
}

static Color snake_head_color(const Game *game) {
    int premium = premium_palette(game);
    return premium < 0 ? BASE_HEAD[game->base_palette % 4] : PREMIUM_HEAD[premium];
}

static void draw_header(const Game *game) {
    char value[24];
    draw_text(48, 34, "SNAKE", 4, snake_head_color(game));
    draw_text(650, 31, "SCORE", 2, MUTED);
    snprintf(value, sizeof(value), "%d", game->score);
    draw_text(650, 51, value, 3, TEXT);
    draw_text(818, 31, "BEST", 2, MUTED);
    snprintf(value, sizeof(value), "%d", game->best_score);
    draw_text(818, 51, value, 3, BASE_HEAD[0]);
    draw_text(390, 31, "LEVEL", 2, MUTED);
    snprintf(value, sizeof(value), "%d", game->score / COLOR_UPGRADE_POINTS + 1);
    draw_text(426, 51, value, 3, snake_head_color(game));
    if (game->boost_effect_active) draw_text(490, 48, "BOOST", 2, ELECTRIC);
    fill_rect(48, 98, WINDOW_W - 96, 1, GRID);
}

static void draw_board(void) {
    fill_rect(BOARD_X - 3, BOARD_Y - 3, BOARD_W * TILE_SIZE + 6, BOARD_H * TILE_SIZE + 6, GRID);
    for (int y = 0; y < BOARD_H; y++) {
        for (int x = 0; x < BOARD_W; x++) {
            Color color = ((x + y) % 2) ? BOARD_A : BOARD_B;
            fill_rect(BOARD_X + x * TILE_SIZE, BOARD_Y + (BOARD_H - 1 - y) * TILE_SIZE,
                      TILE_SIZE, TILE_SIZE, color);
        }
    }
}

static void draw_snake(const Game *game, uint32_t now) {
    int premium = premium_palette(game);
    Color body = snake_body_color(game);
    Color head = snake_head_color(game);
    for (const SnakeSegment *part = game->snake.head; part; part = part->next) {
        SDL_Rect cell = {BOARD_X + part->x * TILE_SIZE + 3,
                         BOARD_Y + (BOARD_H - 1 - part->y) * TILE_SIZE + 3,
                         TILE_SIZE - 6, TILE_SIZE - 6};
        if (premium >= 0) {
            SDL_SetRenderDrawBlendMode(target, SDL_BLENDMODE_BLEND);
            Color aura = part == game->snake.head ? head : body;
            int upgrade_flash = now < game->upgrade_effect_until;
            aura.a = part == game->snake.head
                ? (Uint8)(70 + (now / 18u) % 45u + (upgrade_flash ? 65 : 0))
                : (Uint8)(36 + (upgrade_flash ? 32 : 0));
            fill_rect(cell.x - 4, cell.y - 4, cell.w + 8, cell.h + 8, aura);
            if (part == game->snake.head) {
                aura.a = 35;
                fill_rect(cell.x - 8, cell.y - 8, cell.w + 16, cell.h + 16, aura);
            }
            SDL_SetRenderDrawBlendMode(target, SDL_BLENDMODE_NONE);
        }
        fill_rect(cell.x, cell.y, cell.w, cell.h, part == game->snake.head ? head : body);
        if (part == game->snake.head) {
            set_color(WHITE);
            int ex1 = cell.x + 8, ex2 = cell.x + 18, ey1 = cell.y + 8, ey2 = cell.y + 18;
            if (game->direction == DIR_UP) ey1 = ey2 = cell.y + 7;
            if (game->direction == DIR_DOWN) ey1 = ey2 = cell.y + 19;
            if (game->direction == DIR_LEFT) { ex1 = ex2 = cell.x + 7; ey1 = cell.y + 8; ey2 = cell.y + 18; }
            if (game->direction == DIR_RIGHT) { ex1 = ex2 = cell.x + 19; ey1 = cell.y + 8; ey2 = cell.y + 18; }
            SDL_Rect eye1 = {ex1, ey1, 3, 3}, eye2 = {ex2, ey2, 3, 3};
            SDL_RenderFillRect(target, &eye1);
            SDL_RenderFillRect(target, &eye2);
        }
    }
}

static void draw_food(const Game *game) {
    if (game->food_x >= 0 && game->food_y >= 0) {
        int x = BOARD_X + game->food_x * TILE_SIZE;
        int y = BOARD_Y + (BOARD_H - 1 - game->food_y) * TILE_SIZE;
        fill_rect(x + 8, y + 9, 17, 17, PINK);
        fill_rect(x + 16, y + 5, 3, 6, BASE_HEAD[0]);
        fill_rect(x + 19, y + 5, 5, 3, BASE_BODY[0]);
    }
    if (game->bonus_active) {
        int x = BOARD_X + game->bonus_x * TILE_SIZE;
        int y = BOARD_Y + (BOARD_H - 1 - game->bonus_y) * TILE_SIZE;
        fill_rect(x + 13, y + 5, 7, 22, GOLD);
        fill_rect(x + 5, y + 13, 22, 7, GOLD);
    }
}

static void draw_timed_objects(const Game *game, uint32_t now) {
    for (int i = 0; i < MAX_TRAPS; i++) {
        if (!game->traps[i].active) continue;
        int x = BOARD_X + game->traps[i].x * TILE_SIZE;
        int y = BOARD_Y + (BOARD_H - 1 - game->traps[i].y) * TILE_SIZE;
        fill_rect(x + 5, y + 5, 22, 22, DANGER);
        fill_rect(x + 14, y + 9, 4, 10, BG);
        fill_rect(x + 14, y + 21, 4, 3, BG);
    }
    if (game->speed_boost.active) {
        int x = BOARD_X + game->speed_boost.x * TILE_SIZE;
        int y = BOARD_Y + (BOARD_H - 1 - game->speed_boost.y) * TILE_SIZE;
        int pulse = (int)((now / 90u) % 4u);
        Color halo = {56, 189, 248, (Uint8)(35 + pulse * 11)};
        SDL_SetRenderDrawBlendMode(target, SDL_BLENDMODE_BLEND);
        fill_circle(x + 16, y + 16, 18 + pulse, halo);
        SDL_SetRenderDrawBlendMode(target, SDL_BLENDMODE_NONE);
        fill_circle(x + 16, y + 16, 14, ELECTRIC);
        draw_circle(x + 16, y + 16, 13, WHITE);
        draw_circle(x + 16, y + 16, 9, (Color){125, 211, 252, 255});
        set_color(WHITE);
        for (int w = -1; w <= 1; w++) {
            SDL_RenderDrawLine(target, x + 18 + w, y + 5, x + 11 + w, y + 17);
            SDL_RenderDrawLine(target, x + 11 + w, y + 17, x + 17 + w, y + 17);
            SDL_RenderDrawLine(target, x + 17 + w, y + 17, x + 13 + w, y + 27);
        }
    }
}

static void draw_linked_list(const Game *game) {
    const int panel_x = 48, panel_y = 768, panel_w = WINDOW_W - 96, panel_h = 160;
    draw_panel(panel_x, panel_y, panel_w, panel_h, PANEL);
    draw_text(panel_x + 20, panel_y + 15, "LINKED LIST", 2, ELECTRIC);
    char count[32];
    snprintf(count, sizeof(count), "LENGTH: %d", game->snake.length);
    draw_text(panel_x + panel_w - 20 - text_width(count, 2), panel_y + 15, count, 2, TEXT);
    if (!game->snake.head) {
        draw_centered(panel_y + 65, "START A GAME TO SEE THE SNAKE NODES", 2, MUTED);
        return;
    }

    const SnakeSegment *shown[6];
    int shown_count = 0;
    const SnakeSegment *part = game->snake.head;
    while (part && shown_count < 5) { shown[shown_count++] = part; part = part->next; }
    int shortened = game->snake.length > 6;
    if (!shortened) {
        while (part && shown_count < 6) { shown[shown_count++] = part; part = part->next; }
    } else {
        shown[shown_count++] = game->snake.tail;
    }
    int node_w = 76, node_h = 44, gap = 31;
    int extra = shortened ? 38 : 0;
    int total = shown_count * node_w + (shown_count - 1) * gap + extra;
    int x = (WINDOW_W - total) / 2;
    int y = panel_y + 66;
    for (int i = 0; i < shown_count; i++) {
        int is_head = i == 0, is_tail = i == shown_count - 1;
        Color node = is_head ? (Color){34, 197, 94, 255} : is_tail ? (Color){139, 92, 246, 255} : (Color){8, 145, 178, 255};
        if (shortened && i == shown_count - 1) x += 38;
        const char *label = game->snake.length == 1 ? "HEAD/TAIL" : is_head ? "HEAD" : is_tail ? "TAIL" : "NODE";
        draw_text(x + (node_w - text_width(label, 1)) / 2,
                  y - 15, label, 1, is_head ? (Color){134,239,172,255} : is_tail ? (Color){196,181,253,255} : MUTED);
        fill_rect(x, y, node_w, node_h, node);
        fill_rect(x + 2, y + 2, node_w - 4, node_h - 4, (Color){13, 29, 47, 255});
        char coords[16];
        snprintf(coords, sizeof(coords), "%d:%d", shown[i]->x, shown[i]->y);
        draw_text(x + (node_w - text_width(coords, 2)) / 2, y + 17, coords, 2, is_head ? (Color){134,239,172,255} : is_tail ? (Color){196,181,253,255} : TEXT);
        if (i + 1 < shown_count) {
            int from = x + node_w + 4, to = x + node_w + gap - 5, cy = y + node_h / 2;
            set_color(ELECTRIC);
            SDL_RenderDrawLine(target, from, cy, to, cy);
            SDL_RenderDrawLine(target, to - 5, cy - 4, to, cy);
            SDL_RenderDrawLine(target, to - 5, cy + 4, to, cy);
            x += node_w + gap;
            if (shortened && i == shown_count - 2) {
                draw_text(x - 1, cy - 4, "...", 1, MUTED);
            }
        }
    }
    draw_centered(panel_y + 129, "EACH NODE STORES X:Y  |  NEXT TO TAIL  |  PREV TO HEAD", 1, MUTED);
}

static void draw_overlay(const char *line1, const char *line2, const char *line3, const char *line4) {
    Color shade = {5, 11, 22, 220};
    SDL_SetRenderDrawBlendMode(target, SDL_BLENDMODE_BLEND);
    fill_rect(BOARD_X, BOARD_Y, BOARD_W * TILE_SIZE, BOARD_H * TILE_SIZE, shade);
    SDL_SetRenderDrawBlendMode(target, SDL_BLENDMODE_NONE);
    draw_panel(BOARD_X + 130, BOARD_Y + 145, BOARD_W * TILE_SIZE - 260, 286, PANEL);
    draw_centered(BOARD_Y + 174, line1, 4, WHITE);
    draw_centered(BOARD_Y + 232, line2, 2, TEXT);
    draw_centered(BOARD_Y + 276, line3, 2, MUTED);
    if (line4) draw_centered(BOARD_Y + 316, line4, 2, MUTED);
}

static void draw_music_menu(const Game *game) {
    Color shade = {5, 11, 22, 224};
    SDL_SetRenderDrawBlendMode(target, SDL_BLENDMODE_BLEND);
    fill_rect(BOARD_X, BOARD_Y, BOARD_W * TILE_SIZE, BOARD_H * TILE_SIZE, shade);
    SDL_SetRenderDrawBlendMode(target, SDL_BLENDMODE_NONE);
    draw_panel(BOARD_X + 135, BOARD_Y + 145, BOARD_W * TILE_SIZE - 270, 286, PANEL);
    draw_centered(BOARD_Y + 176, "MUSIC SELECT", 4, ELECTRIC);
    static const char *tracks[] = {"CHIPTUNE", "ARCADE", "TAARIDA 55"};
    for (int i = 0; i < 3; i++) {
        Color tint = i == game->music_track ? (Color){34, 197, 94, 255} : MUTED;
        if (i == game->music_track)
            fill_rect(BOARD_X + 211, BOARD_Y + 238 + i * 35, 346, 27, (Color){22, 54, 70, 255});
        draw_centered(BOARD_Y + 244 + i * 35, tracks[i], 2, tint);
    }
    draw_centered(BOARD_Y + 368, "LEFT RIGHT CHOOSE  |  ENTER SELECT", 1, TEXT);
    draw_centered(BOARD_Y + 390, "TAARIDA 55: CHAABI INSTRUMENTAL", 1, MUTED);
}

static void draw_pickup_effect(const Game *game, uint32_t now) {
    if (!game->effect_kind || now >= game->effect_expires) return;
    uint32_t duration = game->effect_kind == 1 ? 360u : 420u;
    uint32_t age = now - game->effect_started;
    int radius = 8 + (int)(age * 26u / duration);
    int cx = BOARD_X + game->effect_x * TILE_SIZE + TILE_SIZE / 2;
    int cy = BOARD_Y + (BOARD_H - 1 - game->effect_y) * TILE_SIZE + TILE_SIZE / 2;
    Color burst = game->effect_kind == 1 ? PINK : game->effect_kind == 2 ? GOLD : ELECTRIC;
    burst.a = (Uint8)(210u * (game->effect_expires - now) / duration);
    static const int dx[8] = {-1,0,1,-1,1,-1,0,1};
    static const int dy[8] = {-1,-1,-1,0,0,1,1,1};
    SDL_SetRenderDrawBlendMode(target, SDL_BLENDMODE_BLEND);
    for (int i = 0; i < 8; i++)
        fill_rect(cx + dx[i] * radius - 3, cy + dy[i] * radius - 3, 6, 6, burst);
    SDL_SetRenderDrawBlendMode(target, SDL_BLENDMODE_NONE);
}

static void draw_end_flash(const Game *game, uint32_t now) {
    if (now >= game->death_effect_until) return;
    uint32_t remaining = game->death_effect_until - now;
    Color flash = game->won ? GOLD : DANGER;
    flash.a = (Uint8)(105u * remaining / 750u);
    SDL_SetRenderDrawBlendMode(target, SDL_BLENDMODE_BLEND);
    fill_rect(BOARD_X, BOARD_Y, BOARD_W * TILE_SIZE, BOARD_H * TILE_SIZE, flash);
    SDL_SetRenderDrawBlendMode(target, SDL_BLENDMODE_NONE);
}

static void draw_palette_choices(const Game *game) {
    const int chip_y = BOARD_Y + 370;
    const int first_x = BOARD_X + 207;
    for (int i = 0; i < 4; i++) {
        int x = first_x + i * 78;
        if (i == game->base_palette) fill_rect(x - 4, chip_y - 4, 32, 32, WHITE);
        fill_rect(x, chip_y, 24, 24, BASE_BODY[i]);
        fill_rect(x + 5, chip_y + 5, 14, 14, BASE_HEAD[i]);
        char number[2] = {(char)('1' + i), '\0'};
        draw_text(x + 8, chip_y + 34, number, 2, TEXT);
    }
}

void renderer_draw(SDL_Renderer *renderer, const Game *game, uint32_t now) {
    target = renderer;
    set_color(BG);
    SDL_RenderClear(target);
    draw_header(game);
    draw_board();
    if (game->screen != SCREEN_MENU) {
        draw_food(game);
        draw_timed_objects(game, now);
        draw_snake(game, now);
        draw_pickup_effect(game, now);
    }
    draw_end_flash(game, now);
    if (game->screen == SCREEN_MUSIC) {
        draw_music_menu(game);
    } else if (game->screen == SCREEN_MENU) {
        draw_overlay("READY?", "SPACE START  N MUSIC", "1 MINT  2 OCEAN  3 SUNSET", "4 BERRY  PREMIUM AT 100");
        draw_palette_choices(game);
        char footer[48];
        static const char *tracks[] = {"CHIPTUNE", "ARCADE", "TAARIDA 55"};
        snprintf(footer, sizeof(footer), "COLOR: %s  MUSIC: %s  M %s  F11 FULLSCREEN", BASE_NAMES[game->base_palette % 4], tracks[game->music_track % 3], game->music_enabled ? "ON" : "OFF");
        draw_centered(BOARD_Y + BOARD_H * TILE_SIZE + 34, footer, 1, MUTED);
    } else if (game->screen == SCREEN_PAUSE) {
        draw_overlay("PAUSED", "P OR SPACE TO RESUME", "N MUSIC MENU  F11 FULLSCREEN", "ESC QUIT");
    } else if (game->screen == SCREEN_OVER) {
        const char *title = game->won ? "YOU WIN!" : "GAME OVER";
        const char *matplotlib_line = game->matplotlib_missing ? "INSTALL MATPLOTLIB" : "M MATPLOTLIB REPORT";
        draw_overlay(title, "R REPLAY  G GNUPLOT", matplotlib_line, "ESC TO CLOSE");
        char final_score[32];
        snprintf(final_score, sizeof(final_score), "FINAL SCORE: %d", game->score);
        draw_centered(BOARD_Y + BOARD_H * TILE_SIZE + 34, final_score, 2, TEXT);
    } else {
        draw_centered(BOARD_Y + BOARD_H * TILE_SIZE + 34,
                      game->music_enabled ? "ARROWS/WASD  P PAUSE  N MUSIC  M SOUND  F11 FULL" : "ARROWS/WASD  P PAUSE  N MUSIC  M SOUND  F11 FULL",
                      1, MUTED);
    }
    draw_linked_list(game);
    SDL_RenderPresent(target);
}
