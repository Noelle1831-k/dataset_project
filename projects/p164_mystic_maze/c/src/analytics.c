#include "app.h"

static int mean_danger(const GameState *state) {
    if (state->n < 1) {
        return 0;
    }
    return danger_sum(state) / state->n;
}

static int cleared_percent(const GameState *state) {
    if (state->n < 1) {
        return 0;
    }
    return count_cleared(state) * 100 / state->n;
}

void cmd_stats(const GameState *state, const Command *cmd) {
    if (!arity_ok(cmd, 0)) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (state->n < 1) {
        printf("ERR STATE\n");
        return;
    }
    int mean = mean_danger(state);
    int median = median_danger(state);
    int top = top_hero_id(state);
    int alive = alive_count(state);
    int cleared = count_cleared(state);
    int hp_total = living_hp(state);
    int density = cleared_percent(state);
    printf("STATS chambers=%d cleared=%d loot=%d alive=%d mean=%d median=%d top=%d hp=%d density=%d\n",
           state->n, cleared, state->loot_total, alive, mean, median, top, hp_total, density);
}
