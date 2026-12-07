#include "app.h"

void history_init(History *hist) {
    hist->count = 0;
    for (int i = 0; i < MAX_DEPTH; ++i) {
        hist->items[i] = NULL;
    }
}

void history_clear(History *hist) {
    for (int i = 0; i < hist->count; ++i) {
        free(hist->items[i]);
        hist->items[i] = NULL;
    }
    hist->count = 0;
}

void history_push(History *hist, const Snapshot *snap) {
    Snapshot *copy = (Snapshot *)malloc(sizeof(Snapshot));
    if (copy == NULL) {
        return;
    }
    *copy = *snap;
    if (hist->count >= MAX_DEPTH) {
        free(hist->items[0]);
        for (int i = 0; i + 1 < hist->count; ++i) {
            hist->items[i] = hist->items[i + 1];
        }
        hist->count -= 1;
        hist->items[hist->count] = NULL;
    }
    hist->items[hist->count] = copy;
    hist->count += 1;
}

bool history_undo(History *hist, GameState *state) {
    if (hist->count == 0) {
        return false;
    }
    hist->count -= 1;
    Snapshot *snap = hist->items[hist->count];
    hist->items[hist->count] = NULL;
    restore_state(state, snap);
    free(snap);
    return true;
}
