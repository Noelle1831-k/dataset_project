#include "app.h"

void history_init(History *history) {
    history->items = NULL;
    history->count = 0;
    history->capacity = 0;
}

void history_free(History *history) {
    for (int i = 0; i < history->count; ++i) {
        if (!history->items[i].created) {
            layer_free(&history->items[i].prev);
        }
    }
    free(history->items);
    history->items = NULL;
    history->count = 0;
    history->capacity = 0;
}

void history_record(History *history, const char *id, const Layer *previous) {
    if (history->count == history->capacity) {
        int fresh = history->capacity == 0 ? 16 : history->capacity * 2;
        Snapshot *grown = (Snapshot *)realloc(history->items, (size_t)fresh * sizeof(Snapshot));
        if (grown == NULL) {
            return;
        }
        history->items = grown;
        history->capacity = fresh;
    }
    Snapshot *slot = &history->items[history->count];
    strncpy(slot->id, id, ID_MAX);
    slot->id[ID_MAX] = '\0';
    slot->created = (previous == NULL);
    if (previous != NULL) {
        layer_clone(&slot->prev, previous);
    } else {
        slot->prev.pixels = NULL;
    }
    history->count += 1;
    if (history->count > 4096) {
        if (!history->items[0].created) {
            layer_free(&history->items[0].prev);
        }
        for (int j = 1; j < history->count; ++j) {
            history->items[j - 1] = history->items[j];
        }
        history->count -= 1;
    }
}

int history_depth(const History *history) {
    return history->count;
}

bool history_can_undo(const History *history, int count) {
    return count >= 1 && count <= history->count;
}

int history_undo(History *history, Store *store, int count) {
    int done = 0;
    while (done < count && history->count > 0) {
        Snapshot *entry = &history->items[history->count - 1];
        if (entry->created) {
            store_remove(store, entry->id);
        } else {
            store_replace(store, entry->id, &entry->prev);
            layer_free(&entry->prev);
        }
        history->count -= 1;
        done += 1;
    }
    return done;
}
