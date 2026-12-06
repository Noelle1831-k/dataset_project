#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_clear(History *history) {
    history->count = 0;
}

void history_record(History *history, const RaceState *state, const char *kind) {
    if (history->count >= MAX_HISTORY) {
        for (int index = 1; index < history->count; index += 1) {
            history->entries[index - 1] = history->entries[index];
        }
        history->count -= 1;
    }
    store_copy_state(&history->entries[history->count].snapshot, state);
    strncpy(history->entries[history->count].kind, kind, 7);
    history->entries[history->count].kind[7] = '\0';
    history->count += 1;
}

int history_undo(History *history, RaceState *state, char *kind_out) {
    if (history->count <= 0) {
        return 0;
    }
    history->count -= 1;
    strncpy(kind_out, history->entries[history->count].kind, 7);
    kind_out[7] = '\0';
    store_restore_state(state, &history->entries[history->count].snapshot);
    return 1;
}

int history_size(const History *history) {
    return history->count;
}

int history_is_empty(const History *history) {
    return history->count == 0;
}
