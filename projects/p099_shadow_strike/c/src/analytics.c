#include "app.h"

void stats_line(const GameState *state, char *out) {
    int active = 0;
    int total_value = 0;
    int total_difficulty = 0;
    int i = 0;
    while (i < state->target_count) {
        const Target *target = &state->targets[i];
        if (target->status == 0) {
            active += 1;
            total_value += target->value;
            total_difficulty += target->difficulty;
        }
        i += 1;
    }
    int down = state->target_count - active;
    int mean_difficulty = 0;
    if (active > 0) {
        mean_difficulty = total_difficulty / active;
    }
    snprintf(out, OUT_SIZE,
             "S targets=%d active=%d down=%d value=%d score=%d alert=%d avgdiff=%d turns=%d combo=%d",
             state->target_count, active, down, total_value, state->score,
             state->alert, mean_difficulty, state->turn, state->combo);
}
