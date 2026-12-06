#include "app.h"

#include <string.h>

void history_init(History *history) {
    memset(history, 0, sizeof(*history));
    history->top = 0;
}

int history_record(History *history, const char *kind, const char *id, const Shot *old) {
    if (history->top >= APP_MAX_HISTORY) {
        return 0;
    }
    HistoryEntry *entry = &history->entries[history->top];
    memset(entry, 0, sizeof(*entry));
    strncpy(entry->kind, kind, sizeof(entry->kind) - 1);
    strncpy(entry->id, id, APP_MAX_NAME - 1);
    entry->old = *old;
    history->top += 1;
    return 1;
}

int history_pop(History *history, HistoryEntry *out) {
    if (history->top <= 0) {
        return 0;
    }
    history->top -= 1;
    *out = history->entries[history->top];
    return 1;
}

int history_undo(Store *store, History *history, HistoryEntry *out) {
    if (!history_pop(history, out)) {
        return 0;
    }
    if (strcmp(out->kind, "ADD") == 0) {
        store_remove(store, out->id);
    } else {
        store_restore(store, &out->old);
    }
    return 1;
}
