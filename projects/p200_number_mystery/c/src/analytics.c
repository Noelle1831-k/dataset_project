#include "app.h"

void cmd_stats(Store *st, char **toks, int ntok) {
    int total;
    int solved_count = 0;
    int open_count = 0;
    int i;
    long long mean = 0;
    long long score_sum;
    long long best;
    int hints;
    int attempts;
    (void)toks;
    if (ntok != 1) {
        print_err("SYNTAX");
        return;
    }
    total = store_count(st);
    for (i = 0; i < st->count; i += 1) {
        if (st->levels[i].solved) {
            solved_count += 1;
        } else {
            open_count += 1;
        }
    }
    score_sum = store_score_sum(st);
    if (total > 0) {
        mean = score_sum / total;
    }
    best = best_score(st);
    hints = store_hint_sum(st);
    attempts = store_attempt_sum(st);
    printf("STATS levels=%d solved=%d unsolved=%d score=%lld mean=%lld max=%lld hints=%d attempts=%d\n",
           total, solved_count, open_count, score_sum, mean, best, hints, attempts);
}
