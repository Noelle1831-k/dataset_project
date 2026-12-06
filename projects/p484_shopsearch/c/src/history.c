#include "app.h"

void record_action(State *state, const char *action, const char *id, const Product *snapshot) {
    if (state->history_count >= state->history_capacity) {
        int next = state->history_capacity == 0 ? 8 : state->history_capacity * 2;
        Snapshot *grown = (Snapshot *)realloc(state->history,
                                              sizeof(Snapshot) * (size_t)next);
        if (grown == NULL) {
            return;
        }
        state->history = grown;
        state->history_capacity = next;
    }
    Snapshot *entry = &state->history[state->history_count];
    entry->action = copy_text(action);
    entry->id = copy_text(id);
    entry->product = snapshot == NULL ? NULL : clone_product(snapshot);
    state->history_count += 1;
}

int undo_action(State *state, Snapshot *entry) {
    if (state->history_count == 0) {
        return 0;
    }
    state->history_count -= 1;
    Snapshot *source = &state->history[state->history_count];
    entry->action = source->action;
    entry->id = source->id;
    entry->product = source->product;
    if (source->product == NULL) {
        drop_product(state, source->id);
    } else {
        Product *restored = clone_product(source->product);
        if (restored != NULL) {
            put_product(state, restored);
        }
    }
    return 1;
}
