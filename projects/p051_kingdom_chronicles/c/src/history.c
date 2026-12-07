#include "app.h"

static bool history_reserve(History *hist, int needed) {
    if (needed <= hist->cap) {
        return true;
    }
    int next = hist->cap == 0 ? 8 : hist->cap;
    while (next < needed) {
        next *= 2;
    }
    HistoryEntry *grown = (HistoryEntry *)realloc(hist->entries,
                            (size_t)next * sizeof(HistoryEntry));
    if (grown == NULL) {
        return false;
    }
    hist->entries = grown;
    hist->cap = next;
    return true;
}

void history_push(History *hist, const char *label, const Store *store) {
    if (!history_reserve(hist, hist->count + 1)) {
        return;
    }
    HistoryEntry *entry = &hist->entries[hist->count];
    snprintf(entry->label, sizeof(entry->label), "%s", label);
    store_snapshot(store, &entry->snap);
    hist->count += 1;
}

long long history_size(const History *hist) {
    return (long long)hist->count;
}

bool history_empty(const History *hist) {
    return hist->count == 0;
}

bool history_undo(History *hist, Store *store, char *label_out,
                  int label_size) {
    if (hist->count == 0) {
        return false;
    }
    hist->count -= 1;
    HistoryEntry *entry = &hist->entries[hist->count];
    store_restore(store, &entry->snap);
    snprintf(label_out, (size_t)label_size, "%s", entry->label);
    return true;
}
