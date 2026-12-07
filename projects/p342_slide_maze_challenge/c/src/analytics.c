#include "app.h"

int trunc_div(int value, int divisor) {
    if (divisor <= 0) {
        return 0;
    }
    if (value >= 0) {
        return value / divisor;
    }
    return -((-value) / divisor);
}

void print_stats(Store *store) {
    int total = store_count(store);
    int solved = 0;
    int stars = 0;
    int traps = 0;
    int score_sum = 0;
    int moves_sum = 0;
    int index;
    for (index = 0; index < total; index += 1) {
        Level *level = &store->levels[index];
        if (level->status == 1) {
            solved += 1;
        }
        stars += level->stars;
        traps += level->traps;
        score_sum += level->score;
        moves_sum += level->moves;
    }
    Level *best = rank_best(store);
    const char *best_id = best == NULL ? "-" : best->id;
    printf("STATS levels=%d solved=%d playing=%d stars=%d traps=%d "
           "score_sum=%d moves_sum=%d avg_score=%d avg_moves=%d best=%s\n",
           total, solved, total - solved, stars, traps, score_sum, moves_sum,
           trunc_div(score_sum, total), trunc_div(moves_sum, total), best_id);
}
