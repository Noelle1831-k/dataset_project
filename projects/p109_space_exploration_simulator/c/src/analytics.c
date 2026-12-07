#include "app.h"

long long empire_score(const Game *game) {
    long long tech_sum = 0;
    for (int tid = 1; tid <= 3; tid += 1) {
        tech_sum += game->tech[tid];
    }
    return game->credits + (long long)game->colony_count * 100 + total_pop(game) * 10 +
           tech_sum * 50 + total_power(game) * 20;
}

int peak_power(const Game *game) {
    int best = 0;
    for (int i = 0; i < game->ship_count; i += 1) {
        int value = ship_power(game, &game->ships[i]);
        if (value > best) {
            best = value;
        }
    }
    return best;
}

void stats_line(const Game *game, char *out, size_t cap) {
    if (!game->ready) {
        snprintf(out, cap, "ERR STATE");
        return;
    }
    long long tech_sum = 0;
    for (int tid = 1; tid <= 3; tid += 1) {
        tech_sum += game->tech[tid];
    }
    snprintf(out, cap,
             "STATS tick=%d credits=%lld fuel=%lld ships=%d colonies=%d pop=%lld "
             "income=%lld tech=%lld power=%d score=%lld",
             game->tick, game->credits, game->fuel, game->ship_count, game->colony_count,
             total_pop(game), total_income(game), tech_sum, peak_power(game),
             empire_score(game));
}
