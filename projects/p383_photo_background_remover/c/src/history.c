#include "app.h"

int history_push_absent(History *history, const char *op, const char *image_id) {
    if (history->count >= HISTORY_LIMIT) {
        for (int i = 1; i < history->count; ++i) {
            history->entries[i - 1] = history->entries[i];
        }
        history->count -= 1;
    }
    Entry *entry = &history->entries[history->count];
    snprintf(entry->op, sizeof(entry->op), "%s", op);
    snprintf(entry->image_id, sizeof(entry->image_id), "%s", image_id);
    entry->has_snapshot = 0;
    history->count += 1;
    return 1;
}

int history_push_snapshot(History *history, const char *op, const char *image_id, const Image *state) {
    if (history->count >= HISTORY_LIMIT) {
        for (int i = 1; i < history->count; ++i) {
            history->entries[i - 1] = history->entries[i];
        }
        history->count -= 1;
    }
    Entry *entry = &history->entries[history->count];
    snprintf(entry->op, sizeof(entry->op), "%s", op);
    snprintf(entry->image_id, sizeof(entry->image_id), "%s", image_id);
    entry->has_snapshot = 1;
    entry->snapshot = *state;
    history->count += 1;
    return 1;
}

int history_undo(History *history, Store *store, char op_out[8]) {
    if (history->count == 0) {
        fail("EMPTY_UNDO", "");
        return 0;
    }
    Entry entry = history->entries[history->count - 1];
    history->count -= 1;
    if (!entry.has_snapshot) {
        store_discard(store, entry.image_id);
    } else {
        store_restore(store, &entry.snapshot);
    }
    snprintf(op_out, 8, "%s", entry.op);
    return 1;
}
