#ifndef REPORTS_H
#define REPORTS_H

#include "game.h"

void reports_load_game_count(Game *game);
void reports_finish_round(Game *game);
void reports_open_gnuplot(Game *game);
int reports_open_matplotlib(Game *game);

#endif
