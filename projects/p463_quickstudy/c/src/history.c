#include "app.h"

History g_history = {NULL, 0, 0};

void history_clear(void) {
    for (size_t index = 0; index < g_history.count; index += 1) {
        free(g_history.entries[index].items);
    }
    free(g_history.entries);
    g_history.entries = NULL;
    g_history.count = 0;
    g_history.capacity = 0;
}

int history_record(const char *operation, const char *item_id) {
    if (g_history.count == g_history.capacity) {
        size_t next = g_history.capacity == 0 ? 8 : g_history.capacity * 2;
        Snapshot *entries = (Snapshot *)realloc(g_history.entries, next * sizeof(Snapshot));
        if (entries == NULL) {
            return 0;
        }
        g_history.entries = entries;
        g_history.capacity = next;
    }
    Snapshot *entry = &g_history.entries[g_history.count];
    snprintf(entry->op, sizeof(entry->op), "%s", operation);
    snprintf(entry->item_id, sizeof(entry->item_id), "%s", item_id);
    entry->items = store_export(&entry->count);
    g_history.count += 1;
    return (int)g_history.count;
}

int history_depth(void) {
    return (int)g_history.count;
}

void history_undo(void) {
    if (g_history.count == 0) {
        printf("ERR NOTHING\n");
        return;
    }
    g_history.count -= 1;
    Snapshot entry = g_history.entries[g_history.count];
    store_replace_all(entry.items, entry.count);
    printf("OK UNDO %s|%s\n", entry.op, entry.item_id);
    free(entry.items);
}
