#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

int history_depth(const History *history) {
    return history->count;
}

void history_push(History *history, const Entry *entry) {
    if (history->count >= MAX_HISTORY) {
        memmove(&history->entries[0], &history->entries[1],
                (size_t)(MAX_HISTORY - 1) * sizeof(Entry));
        history->count = MAX_HISTORY - 1;
    }
    history->entries[history->count] = *entry;
    history->count += 1;
}

bool history_pop(History *history, Entry *out) {
    if (history->count == 0) {
        return false;
    }
    history->count -= 1;
    *out = history->entries[history->count];
    return true;
}
