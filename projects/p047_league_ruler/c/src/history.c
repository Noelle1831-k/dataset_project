#include "app.h"

void history_record(History *history, const Operation *op)
{
    if (history->count >= LR_MAX_OPS) {
        return;
    }
    history->items[history->count] = *op;
    history->count += 1;
}

const char *history_replay(State *state, const History *history)
{
    int i;
    state->budget = state->base_budget;
    state_reset(state);
    for (i = 0; i < history->count; ++i) {
        const char *error = apply_operation(state, &history->items[i]);
        if (error != NULL) {
            return error;
        }
    }
    return NULL;
}

const char *history_undo(State *state, History *history, int count)
{
    if (count <= 0 || count > history->count) {
        return "UNDO_RANGE";
    }
    history->count -= count;
    return history_replay(state, history);
}
