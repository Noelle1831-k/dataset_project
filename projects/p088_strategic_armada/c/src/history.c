#include "app.h"

void clear_history(Armada *state) {
    for (int i = 0; i < state->hist_depth; i += 1) {
        free(state->hist[i].snap);
        state->hist[i].snap = NULL;
    }
    state->hist_depth = 0;
}

void record_history(Armada *state, const char *name) {
    if (state->hist_depth >= HISTORY_LIMIT) {
        free(state->hist[0].snap);
        state->hist[0].snap = NULL;
        for (int i = 0; i + 1 < state->hist_depth; i += 1) {
            state->hist[i] = state->hist[i + 1];
        }
        state->hist_depth -= 1;
    }
    Snapshot *snap = take_snapshot(state);
    if (snap == NULL) {
        return;
    }
    int slot = state->hist_depth;
    snprintf(state->hist[slot].name, sizeof(state->hist[slot].name), "%s", name);
    state->hist[slot].snap = snap;
    state->hist_depth += 1;
}

int history_depth(const Armada *state) {
    return state->hist_depth;
}

bool undo_history(Armada *state, char *name, size_t cap) {
    if (state->hist_depth == 0) {
        return false;
    }
    state->hist_depth -= 1;
    HistoryEntry *entry = &state->hist[state->hist_depth];
    snprintf(name, cap, "%s", entry->name);
    restore_snapshot(state, entry->snap);
    free(entry->snap);
    entry->snap = NULL;
    return true;
}
