#include "app.h"

static void push_history(State *state, const HistoryEntry *entry) {
    if (state->history_count >= MAX_HISTORY) {
        for (size_t index = 1; index < state->history_count; index += 1) {
            state->history[index - 1] = state->history[index];
        }
        state->history_count -= 1;
    }
    state->history[state->history_count] = *entry;
    state->history_count += 1;
}

void record_add(State *state, long long id) {
    HistoryEntry entry;
    entry.kind = HIST_ADD;
    entry.id = id;
    entry.index = 0;
    memset(&entry.before, 0, sizeof(entry.before));
    push_history(state, &entry);
}

void record_update(State *state, const Shape *before) {
    HistoryEntry entry;
    entry.kind = HIST_UPDATE;
    entry.id = before->id;
    entry.index = 0;
    entry.before = *before;
    push_history(state, &entry);
}

void record_delete(State *state, size_t index, const Shape *before) {
    HistoryEntry entry;
    entry.kind = HIST_DELETE;
    entry.id = before->id;
    entry.index = index;
    entry.before = *before;
    push_history(state, &entry);
}

void history_undo(State *state) {
    if (state->history_count == 0) {
        printf("ERR EMPTY\n");
        return;
    }
    state->history_count -= 1;
    HistoryEntry entry = state->history[state->history_count];
    if (entry.kind == HIST_ADD) {
        int index = store_find(state, entry.id);
        if (index >= 0) {
            store_remove(state, (size_t)index);
        }
    } else if (entry.kind == HIST_UPDATE) {
        Shape *shape = store_get(state, entry.before.id);
        if (shape != NULL) {
            *shape = entry.before;
        }
    } else {
        if (!store_insert(state, entry.index, &entry.before)) {
            printf("ERR FULL\n");
            return;
        }
    }
    printf("OK %zu\n", state->count);
}
