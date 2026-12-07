#include "app.h"

int completed_actions(const State *state)
{
    int total = 0;
    for (int i = 0; i < state->record_count; i += 1) {
        total += state->records[i].actions;
    }
    return total;
}

int mean_actions(const State *state)
{
    if (state->record_count == 0) {
        return 0;
    }
    return completed_actions(state) / state->record_count;
}

int best_actions(const State *state)
{
    if (state->record_count == 0) {
        return 0;
    }
    int best = state->records[0].actions;
    for (int i = 0; i < state->record_count; i += 1) {
        if (state->records[i].actions < best) {
            best = state->records[i].actions;
        }
    }
    return best;
}

void stats_line(const State *state, char out[OUT_LEN])
{
    snprintf(out, OUT_LEN,
             "STATS runs=%d escaped=%d moves=%d slides=%d undos=%d failed=%d "
             "records=%d avg_actions=%d best_actions=%d",
             state->stats.runs, state->stats.escaped, state->stats.moves,
             state->stats.slides, state->stats.undos, state->stats.failed,
             state->record_count, mean_actions(state), best_actions(state));
}
