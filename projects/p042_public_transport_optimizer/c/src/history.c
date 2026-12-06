#include "app.h"

const char *history_kind_name(int kind) {
    if (kind == HIST_STOP_ADD) {
        return "STOP_ADD";
    }
    if (kind == HIST_ROUTE_ADD) {
        return "ROUTE_ADD";
    }
    if (kind == HIST_ROUTE_UPD) {
        return "ROUTE_UPD";
    }
    return "ROUTE_DEL";
}

void history_record(History *history, int kind, const char *id, const Route *route) {
    if (history->count >= MAX_HISTORY) {
        for (int index = 1; index < history->count; index += 1) {
            history->entries[index - 1] = history->entries[index];
        }
        history->count -= 1;
    }
    HistoryEntry *entry = &history->entries[history->count];
    entry->kind = kind;
    copy_id(entry->id, id);
    if (route != NULL) {
        entry->route = *route;
    } else {
        memset(&entry->route, 0, sizeof(Route));
    }
    history->count += 1;
}

const char *history_undo(History *history, Store *store) {
    if (history->count == 0) {
        return NULL;
    }
    history->count -= 1;
    HistoryEntry *entry = &history->entries[history->count];
    if (entry->kind == HIST_STOP_ADD) {
        store_remove_stop(store, entry->id);
    } else if (entry->kind == HIST_ROUTE_ADD) {
        store_remove_route(store, entry->id);
    } else {
        store_add_route(store, &entry->route);
    }
    return history_kind_name(entry->kind);
}
