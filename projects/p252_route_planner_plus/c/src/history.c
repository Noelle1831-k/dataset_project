#include "app.h"

void history_init(History *history, int limit)
{
    history->entries = NULL;
    history->count = 0;
    history->capacity = 0;
    history->limit = limit;
}

void history_free(History *history)
{
    for (int i = 0; i < history->count; i++) {
        free(history->entries[i].items);
    }
    free(history->entries);
    history->entries = NULL;
    history->count = 0;
    history->capacity = 0;
}

static int grow_history(History *history)
{
    int capacity;
    HistoryEntry *entries;
    if (history->count < history->capacity) {
        return 1;
    }
    capacity = history->capacity == 0 ? 8 : history->capacity * 2;
    entries = (HistoryEntry *)realloc(history->entries,
                                      sizeof(HistoryEntry) * (size_t)capacity);
    if (entries == NULL) {
        return 0;
    }
    history->entries = entries;
    history->capacity = capacity;
    return 1;
}

void history_remember(History *history, const char *label, Store *store)
{
    HistoryEntry *entry = NULL;
    Route *saved = NULL;
    if (history->count == history->limit) {
        free(history->entries[0].items);
        for (int i = 1; i < history->count; i++) {
            history->entries[i - 1] = history->entries[i];
        }
        history->count--;
    }
    if (!grow_history(history)) {
        return;
    }
    entry = &history->entries[history->count];
    snprintf(entry->label, LABEL_MAX, "%s", label);
    entry->count = store->count;
    entry->items = NULL;
    if (store->count > 0) {
        saved = (Route *)malloc(sizeof(Route) * (size_t)store->count);
        if (saved == NULL) {
            return;
        }
        memcpy(saved, store->items, sizeof(Route) * (size_t)store->count);
        entry->items = saved;
    }
    history->count++;
}

int history_undo(History *history, Store *store, char *label, int cap)
{
    HistoryEntry *entry = NULL;
    Route *items = NULL;
    if (history->count == 0) {
        return 0;
    }
    entry = &history->entries[history->count - 1];
    snprintf(label, (size_t)cap, "%s", entry->label);
    if (entry->count > 0) {
        items = (Route *)malloc(sizeof(Route) * (size_t)entry->count);
        if (items == NULL) {
            return 0;
        }
        memcpy(items, entry->items, sizeof(Route) * (size_t)entry->count);
    }
    free(store->items);
    store->items = items;
    store->count = entry->count;
    store->capacity = entry->count;
    free(entry->items);
    entry->items = NULL;
    history->count--;
    return 1;
}

int history_depth(History *history)
{
    return history->count;
}
