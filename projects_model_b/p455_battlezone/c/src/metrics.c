#include "common.h"

static int64_t median(int64_t *values, int count) {
    if (count == 0) return 0;
    for (int index = 1; index < count; ++index) {
        int64_t key = values[index];
        int slot = index;
        while (slot > 0 && values[slot - 1] > key) {
            values[slot] = values[slot - 1];
            --slot;
        }
        values[slot] = key;
    }
    return values[(count - 1) / 2];
}

void met_summary(const ArenaState *state) {
    int64_t hp_sum = 0, kills = 0, shots = 0, score_sum = 0, score_max = 0;
    int64_t hp_values[MAX_TANKS];
    int living = 0;
    for (int index = 0; index < state->count; ++index) {
        const Tank *tank = &state->tanks[index];
        kills += tank->kills;
        shots += tank->shots;
        score_sum += tank->score;
        if (tank->score > score_max) score_max = tank->score;
        if (tank->alive) {
            hp_values[living++] = tank->hp;
            hp_sum += tank->hp;
        }
    }
    int64_t mean = living == 0 ? 0 : hp_sum / living;
    printf("ARENA size=%" PRId64 " turn=%" PRId64 " total=%d alive=%d\n",
           state->size, state->turn, state->count, living);
    printf("STATS kills=%" PRId64 " shots=%" PRId64 " hp_sum=%" PRId64
           " hp_mean=%" PRId64 " hp_median=%" PRId64 " score_sum=%" PRId64
           " score_max=%" PRId64 "\n", kills, shots, hp_sum, mean,
           median(hp_values, living), score_sum, score_max);
}

void met_ranking(const Tank *const *rows, int count) {
    for (int index = 0; index < count; ++index) {
        const Tank *tank = rows[index];
        printf("RANK rank=%d id=%s kills=%" PRId64 " score=%" PRId64 " hp=%" PRId64 "\n",
               index + 1, tank->id, tank->kills, tank->score, tank->hp);
    }
}
