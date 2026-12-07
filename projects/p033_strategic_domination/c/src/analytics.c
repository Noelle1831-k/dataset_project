#include "app.h"

void stats_command(const GameState *state, char *out, size_t cap) {
    if (state->n <= 0) {
        snprintf(out, cap, "ERR STATE");
        return;
    }
    int owned = 0;
    int enemy = 0;
    int troops = 0;
    int forts = 0;
    int score_sum = 0;
    for (int index = 0; index < state->n; ++index) {
        const Province *province = &state->provinces[index];
        if (province->owner == 'P') {
            owned += 1;
        } else {
            enemy += 1;
        }
        troops += province->garrison;
        forts += province->fort;
        score_sum += province_score(province);
    }
    int average = score_sum / state->n;
    snprintf(out, cap, "STATS %d %d %d %d %d %d %d %d", state->turns,
             state->gold, state->manpower, owned, enemy, troops, forts,
             average);
}
