#include "app.h"

void history_init(History *hist) {
    hist->len = 0;
    hist->cap = 0;
    hist->items = NULL;
}

void history_free(History *hist) {
    for (int i = 0; i < hist->len; i += 1) {
        store_free(hist->items[i].snapshot);
        hist->items[i].snapshot = NULL;
    }
    free(hist->items);
    hist->items = NULL;
    hist->len = 0;
    hist->cap = 0;
}

int history_trim(History *hist) {
    int removed = 0;
    while (hist->len > MAX_HISTORY) {
        store_free(hist->items[0].snapshot);
        for (int i = 0; i + 1 < hist->len; i += 1) {
            hist->items[i] = hist->items[i + 1];
        }
        hist->len -= 1;
        removed += 1;
    }
    return removed;
}

void history_record(History *hist, const Store *store, const char *label) {
    if (hist->len >= hist->cap) {
        int next = hist->cap == 0 ? 8 : hist->cap * 2;
        HistoryEntry *grown = (HistoryEntry *)realloc(hist->items, sizeof(HistoryEntry) * (size_t)next);
        if (grown == NULL) {
            fail(ERR_MEMORY);
            exit(1);
        }
        hist->items = grown;
        hist->cap = next;
    }
    HistoryEntry *entry = &hist->items[hist->len];
    entry->snapshot = store_clone(store);
    snprintf(entry->label, sizeof(entry->label), "%s", label);
    hist->len += 1;
    history_trim(hist);
}

int history_undo(History *hist, Store *store, char *label_out, size_t label_size) {
    if (hist->len == 0) {
        return 0;
    }
    HistoryEntry *entry = &hist->items[hist->len - 1];
    snprintf(label_out, label_size, "%s", entry->label);
    store_restore(store, entry->snapshot);
    store_free(entry->snapshot);
    hist->len -= 1;
    return 1;
}

int history_depth(const History *hist) {
    return hist->len;
}
