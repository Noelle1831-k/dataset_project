#include "app.h"

static void copy_text(char *dst, const char *src, size_t cap) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

void history_record_add(History *history, const Item *item) {
    if (history->count >= MAX_HISTORY) {
        return;
    }
    HistoryEntry *entry = &history->entries[history->count];
    copy_text(entry->kind, "ADD", sizeof(entry->kind));
    copy_text(entry->ident, item->ident, sizeof(entry->ident));
    entry->item = *item;
    entry->old_value = 0;
    entry->has_item = true;
    history->count++;
}

void history_record_update(History *history, const char *ident, long long old_value) {
    if (history->count >= MAX_HISTORY) {
        return;
    }
    HistoryEntry *entry = &history->entries[history->count];
    copy_text(entry->kind, "UPDATE", sizeof(entry->kind));
    copy_text(entry->ident, ident, sizeof(entry->ident));
    memset(&entry->item, 0, sizeof(entry->item));
    entry->old_value = old_value;
    entry->has_item = false;
    history->count++;
}

void history_record_delete(History *history, const Item *item) {
    if (history->count >= MAX_HISTORY) {
        return;
    }
    HistoryEntry *entry = &history->entries[history->count];
    copy_text(entry->kind, "DEL", sizeof(entry->kind));
    copy_text(entry->ident, item->ident, sizeof(entry->ident));
    entry->item = *item;
    entry->old_value = 0;
    entry->has_item = true;
    history->count++;
}

bool history_empty(History *history) {
    return history->count == 0;
}

bool history_undo(Store *store, History *history, HistoryEntry *action) {
    if (history->count == 0) {
        return false;
    }
    *action = history->entries[history->count - 1];
    history->count--;
    if (strcmp(action->kind, "ADD") == 0) {
        Item removed;
        store_remove(store, action->ident, &removed);
    } else if (strcmp(action->kind, "UPDATE") == 0) {
        long long old_value = 0;
        store_update(store, action->ident, action->old_value, &old_value);
    } else if (action->has_item) {
        store_restore(store, &action->item);
    }
    return true;
}

int history_depth(History *history) {
    return history->count;
}
