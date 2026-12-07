#include "app.h"

long long analytics_energy(const Board *b) {
    long long total = 0;
    int r;
    int c;
    for (r = 0; r < b->rows; r += 1) {
        for (c = 0; c < b->cols; c += 1) {
            if (b->cell[r][c] == 1) {
                total += (long long)(r + 1) * (long long)(c + 1);
            }
        }
    }
    return total;
}

void analytics_eval_report(const Board *b, char *out) {
    PressList presses;
    int on = board_on_count(b);
    int solvable = 1;
    if (on == 0) {
        strcpy(out, "EVAL on=0 energy=0 solvable=1");
        return;
    }
    if (!solve_board(b, &presses)) {
        solvable = 0;
    }
    snprintf(out, OUT_SIZE, "EVAL on=%d energy=%lld solvable=%d",
             on, analytics_energy(b), solvable);
}

void analytics_stats_report(const Board *b, const History *h,
                            const Stats *s, char *out) {
    snprintf(out, OUT_SIZE,
             "STATS presses=%lld sets=%lld undos=%lld solves=%lld depth=%d on=%d",
             s->presses, s->sets, s->undos, s->solves,
             hist_size(h), board_on_count(b));
}
