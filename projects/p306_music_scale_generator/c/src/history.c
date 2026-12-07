#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

static void history_push(History *history, const HistoryEntry *entry) {
    if (history->count >= MAX_HISTORY) {
        for (int index = 1; index < history->count; index += 1) {
            history->entries[index - 1] = history->entries[index];
        }
        history->count -= 1;
    }
    history->entries[history->count] = *entry;
    history->count += 1;
}

void history_record_create(History *history, const char *scale_id) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = HIST_CREATE;
    strncpy(entry.scale_id, scale_id, sizeof(entry.scale_id) - 1);
    history_push(history, &entry);
}

void history_record_update(History *history, const char *scale_id, const Scale *before) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = HIST_UPDATE;
    strncpy(entry.scale_id, scale_id, sizeof(entry.scale_id) - 1);
    entry.root = before->root;
    entry.degrees = before->degrees;
    for (int index = 0; index < before->degrees; index += 1) {
        entry.pattern[index] = before->pattern[index];
    }
    history_push(history, &entry);
}

void history_record_delete(History *history, const char *scale_id, const Scale *before) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = HIST_DELETE;
    strncpy(entry.scale_id, scale_id, sizeof(entry.scale_id) - 1);
    entry.root = before->root;
    entry.degrees = before->degrees;
    for (int index = 0; index < before->degrees; index += 1) {
        entry.pattern[index] = before->pattern[index];
    }
    history_push(history, &entry);
}

int history_undo(History *history, int steps, Store *store) {
    int done = 0;
    while (done < steps) {
        if (history->count == 0) {
            break;
        }
        history->count -= 1;
        HistoryEntry entry = history->entries[history->count];
        if (entry.kind == HIST_CREATE) {
            store_remove(store, entry.scale_id);
        } else if (entry.kind == HIST_UPDATE) {
            int found = store_find(store, entry.scale_id);
            if (found >= 0) {
                store->items[found].root = entry.root;
                store->items[found].degrees = entry.degrees;
                for (int index = 0; index < entry.degrees; index += 1) {
                    store->items[found].pattern[index] = entry.pattern[index];
                }
            }
        } else {
            Scale scale;
            memset(&scale, 0, sizeof(scale));
            strncpy(scale.scale_id, entry.scale_id, sizeof(scale.scale_id) - 1);
            scale.root = entry.root;
            scale.degrees = entry.degrees;
            for (int index = 0; index < entry.degrees; index += 1) {
                scale.pattern[index] = entry.pattern[index];
            }
            store_put(store, &scale);
        }
        done += 1;
    }
    return done;
}
