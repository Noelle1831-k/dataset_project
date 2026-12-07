#include "app.h"

void history_push_node(Store *store, int color, int r, int c) {
    HistoryEntry entry;
    entry.kind = KIND_NODE;
    entry.color = color;
    entry.count = 1;
    entry.cells[0].r = r;
    entry.cells[0].c = c;
    entry.prev[0] = 0;
    store_push_history(store, &entry);
}

void history_push_link(Store *store, int color, const Coord cells[],
                       const int prev[], int count) {
    HistoryEntry entry;
    entry.kind = KIND_LINK;
    entry.color = color;
    entry.count = count;
    int i;
    for (i = 0; i < count; i += 1) {
        entry.cells[i] = cells[i];
        entry.prev[i] = prev[i];
    }
    store_push_history(store, &entry);
}

bool history_undo(Store *store, char out[], size_t cap) {
    HistoryEntry entry;
    if (!store_pop_history(store, &entry)) {
        return false;
    }
    if (entry.kind == KIND_NODE) {
        int r = entry.cells[0].r;
        int c = entry.cells[0].c;
        store_put(store, r, c, 0);
        store_remove_anchor(store, entry.color, r, c);
        snprintf(out, cap, "OK UNDO NODE %d %d %d", entry.color, r, c);
        return true;
    }
    int i;
    for (i = 0; i < entry.count; i += 1) {
        store_put(store, entry.cells[i].r, entry.cells[i].c, entry.prev[i]);
    }
    store_clear_link(store, entry.color);
    snprintf(out, cap, "OK UNDO LINK %d %d", entry.color, entry.count);
    return true;
}
