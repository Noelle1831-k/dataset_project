#include "app.h"

History *new_history(void) {
    History *history = (History *)malloc(sizeof(History));
    if (history == NULL) {
        return NULL;
    }
    history->items = (Action *)calloc(HISTORY_INITIAL, sizeof(Action));
    if (history->items == NULL) {
        free(history);
        return NULL;
    }
    history->count = 0;
    history->capacity = HISTORY_INITIAL;
    return history;
}

void free_history(History *history) {
    if (history == NULL) {
        return;
    }
    free(history->items);
    free(history);
}

void record_action(History *history, const char *action, const char *id,
                   const Entry *before, bool has_before) {
    Action *record;
    if (history->count >= history->capacity) {
        int next = history->capacity * 2;
        Action *grown = (Action *)realloc(
            history->items, (size_t)next * sizeof(Action)
        );
        if (grown == NULL) {
            return;
        }
        history->items = grown;
        history->capacity = next;
    }
    record = &history->items[history->count];
    copy_text(record->action, sizeof(record->action), action);
    copy_text(record->id, sizeof(record->id), id);
    record->has_before = has_before ? 1 : 0;
    if (before != NULL) {
        record->before = *before;
    }
    history->count += 1;
}

bool undo_last(Store *store, History *history, Action *record) {
    Entry removed;
    if (history->count == 0) {
        return false;
    }
    history->count -= 1;
    *record = history->items[history->count];
    if (strcmp(record->action, "ADD") == 0) {
        store_remove(store, record->id, &removed);
    } else if (strcmp(record->action, "UPDATE") == 0) {
        if (record->has_before) {
            Entry *current = store_get(store, record->id);
            if (current == NULL) {
                store_insert(store, &record->before);
            } else {
                *current = record->before;
            }
        }
    } else if (strcmp(record->action, "DELETE") == 0) {
        if (record->has_before && !store_exists(store, record->id)) {
            store_insert(store, &record->before);
        }
    }
    return true;
}
