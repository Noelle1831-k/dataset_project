#include "app.h"

int run_through(const Store *st, int r, int c, char tile, int dr, int dc) {
    int total = 1;
    int nr = r + dr;
    int nc = c + dc;
    while (store_in_range(st, nr, nc) && store_cell(st, nr, nc) == tile) {
        total += 1;
        nr += dr;
        nc += dc;
    }
    nr = r - dr;
    nc = c - dc;
    while (store_in_range(st, nr, nc) && store_cell(st, nr, nc) == tile) {
        total += 1;
        nr -= dr;
        nc -= dc;
    }
    return total;
}

int place_gain(const Store *st, int r, int c, char tile, int value) {
    int gain = value;
    int dr[4] = {1, -1, 0, 0};
    int dc[4] = {0, 0, 1, -1};
    for (int d = 0; d < 4; d += 1) {
        int nr = r + dr[d];
        int nc = c + dc[d];
        if (!store_in_range(st, nr, nc)) {
            continue;
        }
        char other = store_cell(st, nr, nc);
        if (other == '.') {
            continue;
        }
        if (other == tile) {
            gain += 2;
        } else {
            gain += 1;
        }
    }
    int horizontal = run_through(st, r, c, tile, 0, 1);
    if (horizontal >= 3) {
        gain += 3 * horizontal;
    }
    int vertical = run_through(st, r, c, tile, 1, 0);
    if (vertical >= 3) {
        gain += 3 * vertical;
    }
    return gain;
}

int trunc_div(int num, int den) {
    if (den == 0) {
        return 0;
    }
    if (num < 0) {
        return -((-num) / den);
    }
    return num / den;
}

void cmd_stats(Store *st, char **args, int argc, char *out) {
    (void)args;
    if (argc != 0) {
        strcpy(out, "ERR BAD_ARGS");
        return;
    }
    if (st->n_players == 0) {
        strcpy(out, "ERR NO_INIT");
        return;
    }
    int mean = trunc_div(store_score_sum(st), st->n_players);
    snprintf(out, OUT_SIZE, "STATS %d %d %d %d %d",
             store_total_tiles(st), st->played, st->undone,
             store_best_score(st), mean);
}
