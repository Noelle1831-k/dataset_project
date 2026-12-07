#include "app.h"

void history_init(History *history) {
    history->entries = NULL;
    history->count = 0;
    history->capacity = 0;
}

void history_free(History *history) {
    if (history->entries != NULL) {
        free(history->entries);
    }
    history->entries = NULL;
    history->count = 0;
    history->capacity = 0;
}

static int history_reserve(History *history, int needed) {
    if (needed <= history->capacity) {
        return 1;
    }
    int next = history->capacity == 0 ? 16 : history->capacity * 2;
    while (next < needed) {
        next = next * 2;
    }
    HistoryEntry *grown = (HistoryEntry *)realloc(history->entries,
                                                 sizeof(HistoryEntry) * (size_t)next);
    if (grown == NULL) {
        return 0;
    }
    history->entries = grown;
    history->capacity = next;
    return 1;
}

void history_push(History *history, const char *op, const char *track_id,
                  int present, const Track *pre) {
    if (history->count >= 5000) {
        int index = 1;
        while (index < history->count) {
            history->entries[index - 1] = history->entries[index];
            index += 1;
        }
        history->count -= 1;
    }
    if (!history_reserve(history, history->count + 1)) {
        return;
    }
    HistoryEntry *slot = &history->entries[history->count];
    memset(slot, 0, sizeof(HistoryEntry));
    strncpy(slot->op, op, 7);
    strncpy(slot->id, track_id, MAX_ID_LEN + 7);
    slot->present = present;
    if (present) {
        slot->snapshot = *pre;
    }
    history->count += 1;
}

int history_pop(History *history, HistoryEntry *out) {
    if (history->count == 0) {
        return 0;
    }
    *out = history->entries[history->count - 1];
    history->count -= 1;
    return 1;
}

int history_empty(const History *history) {
    return history->count == 0;
}
