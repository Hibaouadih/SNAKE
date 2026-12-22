#include <stdio.h>
#include <stdlib.h>
#include "reports.h"

static void save_score_steps(const Game *game) {
    FILE *file = fopen("snake_scores.dat", "w");
    if (!file) return;
    for (int i = 0; i < game->score_count; i++)
        fprintf(file, "%d %d\n", i, game->score_steps[i]);
    fclose(file);
}

void reports_load_game_count(Game *game) {
    FILE *file = fopen("snake_history.csv", "r");
    if (!file) return;
    char line[96];
    while (fgets(line, sizeof(line), file))
        if (line[0] >= '0' && line[0] <= '9') game->games_played++;
    fclose(file);
}

void reports_finish_round(Game *game) {
    if (game->round_recorded || game->score_count == 0) return;
    game->round_recorded = 1;
    save_score_steps(game);
    FILE *file = fopen("snake_history.csv", "a+");
    if (!file) return;
    fseek(file, 0, SEEK_END);
    if (ftell(file) == 0) fputs("game,score\n", file);
    fprintf(file, "%d,%d\n", ++game->games_played, game->score);
    fclose(file);
}

void reports_open_gnuplot(Game *game) {
    reports_finish_round(game);
    save_score_steps(game);
    FILE *plot = popen("gnuplot -persist", "w");
    if (!plot) return;
    fprintf(plot, "set term qt size 820,520 enhanced font 'Arial,12' title 'Snake - score' noraise\n");
    fprintf(plot, "set title 'PROGRESSION DU SCORE' textcolor rgb '#e2e8f0' font 'Arial,16'\n");
    fprintf(plot, "set xlabel 'Recompenses'; set ylabel 'Score'\n");
    fprintf(plot, "set grid lc rgb '#334155'; set border lc rgb '#64748b'; set key off\n");
    fprintf(plot, "set object 1 rectangle from screen 0,0 to screen 1,1 behind fillcolor rgb '#0b1220' fillstyle solid 1.0\n");
    fprintf(plot, "plot 'snake_scores.dat' using 1:2 with linespoints lw 3 pt 7 ps 1.2 lc rgb '#22c55e' title 'Score'\n");
    fprintf(plot, "exit\n");
    pclose(plot);
}

int reports_open_matplotlib(Game *game) {
    reports_finish_round(game);
    int status = system("if [ -x .venv/bin/python ]; then MPLCONFIGDIR=.matplotlib_cache .venv/bin/python matplotlib_report.py; else MPLCONFIGDIR=.matplotlib_cache python3 matplotlib_report.py; fi");
    return status == 0;
}
