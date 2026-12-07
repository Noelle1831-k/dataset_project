#include "app.h"

void history_push(State *state, const char *name) {
    Snapshot *slot;
    int index;
    if (state->undo_count < UNDO_MAX) {
        index = (state->undo_head + state->undo_count) % UNDO_MAX;
        state->undo_count += 1;
    } else {
        index = state->undo_head;
        state->undo_head = (state->undo_head + 1) % UNDO_MAX;
    }
    slot = &state->undo[index];
    memcpy(slot->name, name, strlen(name) + 1);
    slot->grid = state->grid;
    slot->count = state->count;
    if (state->count > 0) {
        memcpy(slot->shapes, state->shapes, sizeof(Shape) * (size_t)state->count);
    }
}

int history_undo(State *state, char *name_out) {
    Snapshot *slot;
    int index;
    if (state->undo_count == 0) {
        return 0;
    }
    index = (state->undo_head + state->undo_count - 1) % UNDO_MAX;
    slot = &state->undo[index];
    state->grid = slot->grid;
    state->count = slot->count;
    if (slot->count > 0) {
        memcpy(state->shapes, slot->shapes, sizeof(Shape) * (size_t)slot->count);
    }
    memcpy(name_out, slot->name, strlen(slot->name) + 1);
    state->undo_count -= 1;
    return 1;
}

int history_depth(const State *state) {
    return state->undo_count;
}
