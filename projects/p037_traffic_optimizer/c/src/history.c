#include "app.h"

void history_record_add(struct History *history, int road_index) {
    if (history->count >= MAX_HISTORY) {
        return;
    }
    struct HistoryEntry *entry = &history->entries[history->count];
    entry->action = 1;
    entry->road_index = road_index;
    entry->congestion = 0;
    entry->accidents = 0;
    history->count += 1;
}

void history_record_update(struct History *history, int road_index, int congestion, int accidents) {
    if (history->count >= MAX_HISTORY) {
        return;
    }
    struct HistoryEntry *entry = &history->entries[history->count];
    entry->action = 2;
    entry->road_index = road_index;
    entry->congestion = congestion;
    entry->accidents = accidents;
    history->count += 1;
}

void history_record_delete(struct History *history, int road_index) {
    if (history->count >= MAX_HISTORY) {
        return;
    }
    struct HistoryEntry *entry = &history->entries[history->count];
    entry->action = 3;
    entry->road_index = road_index;
    entry->congestion = 0;
    entry->accidents = 0;
    history->count += 1;
}

int history_undo(struct History *history, struct Store *store) {
    if (history->count == 0) {
        return 0;
    }
    history->count -= 1;
    struct HistoryEntry entry = history->entries[history->count];
    if (entry.road_index < 0 || entry.road_index >= store->count) {
        return 0;
    }
    struct Road *road = &store->roads[entry.road_index];
    if (entry.action == 1) {
        if (road->active) {
            store_deactivate(store, entry.road_index);
        }
        return 1;
    }
    if (entry.action == 2) {
        road->congestion = entry.congestion;
        road->accidents = entry.accidents;
        if (!road->active) {
            store_activate(store, entry.road_index);
        }
        return 2;
    }
    if (entry.action == 3) {
        if (!road->active) {
            store_activate(store, entry.road_index);
        }
        return 3;
    }
    return 0;
}
