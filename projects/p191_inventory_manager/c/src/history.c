#include "app.h"

void capture(const State *state, Snapshot *snap) {
    snap->cash = state->cash;
    snap->capacity = state->capacity;
    snap->tick = state->tick;
    snap->holding = state->holding;
    snap->cogs = state->cogs;
    snap->sku_count = state->sku_count;
    memcpy(snap->skus, state->skus, sizeof(Sku) * (size_t)state->sku_count);
}

void push_history(State *state) {
    Snapshot *slot = NULL;
    if (state->hist_count >= MAX_HISTORY) {
        memmove(&state->history[0], &state->history[1],
                sizeof(Snapshot) * (size_t)(MAX_HISTORY - 1));
        state->hist_count = MAX_HISTORY - 1;
    }
    slot = &state->history[state->hist_count];
    capture(state, slot);
    state->hist_count += 1;
}

void restore(State *state, const Snapshot *snap) {
    state->cash = snap->cash;
    state->capacity = snap->capacity;
    state->tick = snap->tick + 1;
    state->holding = snap->holding;
    state->cogs = snap->cogs;
    state->sku_count = snap->sku_count;
    memcpy(state->skus, snap->skus, sizeof(Sku) * (size_t)snap->sku_count);
}

void cmd_undo(State *state, const char tokens[][TOKEN_LEN], int count, char *out) {
    Snapshot snap;
    (void)tokens;
    if (count != 1) {
        strcpy(out, ERR_ARGS);
        return;
    }
    if (!state->ready) {
        strcpy(out, ERR_STATE);
        return;
    }
    if (state->hist_count == 0) {
        strcpy(out, ERR_UNDO);
        return;
    }
    state->hist_count -= 1;
    snap = state->history[state->hist_count];
    restore(state, &snap);
    snprintf(out, OUT_SIZE, "OK UNDO %lld %lld", state->tick, state->cash);
}
