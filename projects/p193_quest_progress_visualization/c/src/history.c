#include "app.h"

void history_record(State *state) {
    if (state->history_count >= MAX_HISTORY) {
        free(state->history[0].items);
        memmove(&state->history[0], &state->history[1],
                sizeof(Snapshot) * (MAX_HISTORY - 1));
        state->history_count -= 1;
    }
    Snapshot *slot = &state->history[state->history_count];
    slot->count = state->count;
    slot->items = NULL;
    if (state->count > 0) {
        slot->items = (Quest *)malloc(sizeof(Quest) * (size_t)state->count);
        if (slot->items == NULL) {
            return;
        }
        memcpy(slot->items, state->quests, sizeof(Quest) * (size_t)state->count);
    }
    state->history_count += 1;
}

bool history_undo(State *state) {
    if (state->history_count <= 0) {
        return false;
    }
    Snapshot *slot = &state->history[state->history_count - 1];
    if (slot->count > 0) {
        memcpy(state->quests, slot->items, sizeof(Quest) * (size_t)slot->count);
    }
    state->count = slot->count;
    free(slot->items);
    slot->items = NULL;
    slot->count = 0;
    state->history_count -= 1;
    return true;
}

void history_clear(State *state) {
    int index = 0;
    while (index < state->history_count) {
        free(state->history[index].items);
        state->history[index].items = NULL;
        state->history[index].count = 0;
        index += 1;
    }
    state->history_count = 0;
}

bool history_available(const State *state) {
    return state->history_count > 0;
}

int history_depth(const State *state) {
    return state->history_count;
}

int latest_snapshot_size(const State *state) {
    if (state->history_count <= 0) {
        return 0;
    }
    return state->history[state->history_count - 1].count;
}
