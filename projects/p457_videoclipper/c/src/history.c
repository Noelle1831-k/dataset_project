#include "app.h"

void record_add(Store *store, const char *clip_id) {
    if (store->history_count >= MAX_HISTORY) {
        return;
    }
    HistoryEntry *entry = &store->history[store->history_count];
    entry->action = ACT_ADD;
    snprintf(entry->id, ID_MAX, "%s", clip_id);
    entry->has_item = 0;
    store->history_count += 1;
}

void record_change(Store *store, int action, const Clip *clip) {
    if (store->history_count >= MAX_HISTORY) {
        return;
    }
    HistoryEntry *entry = &store->history[store->history_count];
    entry->action = action;
    snprintf(entry->id, ID_MAX, "%s", clip->id);
    entry->has_item = 1;
    entry->item = *clip;
    store->history_count += 1;
}

int undo(Store *store, long long steps) {
    if (steps <= 0 || steps > (long long)store->history_count) {
        return 0;
    }
    long long count = 0;
    while (count < steps) {
        HistoryEntry entry = store->history[store->history_count - 1];
        store->history_count -= 1;
        if (entry.action == ACT_ADD) {
            remove_clip(store, entry.id);
        } else if (entry.action == ACT_TRIM || entry.action == ACT_DELETE) {
            if (entry.has_item) {
                put_clip(store, &entry.item);
            }
        }
        count += 1;
    }
    return 1;
}
