#include "app.h"

static const char *action_name(int action) {
    if (action == 0) {
        return "ADD";
    }
    if (action == 1) {
        return "UPDATE";
    }
    if (action == 2) {
        return "DELETE";
    }
    return "UNKNOWN";
}

int record_action(History *history, int action, const Road *road) {
    if (action < 0 || action > 2 || history->count >= MAX_HISTORY) {
        return 0;
    }
    history->entries[history->count].action = action;
    history->entries[history->count].road = *road;
    history->count += 1;
    return 1;
}

int undo(Store *store, History *history, char *action, char *id) {
    HistoryEntry entry;
    if (history->count == 0) {
        return 0;
    }
    history->count -= 1;
    entry = history->entries[history->count];
    if (entry.action == 0) {
        store_remove(store, entry.road.id);
    } else if (entry.action == 1 || entry.action == 2) {
        store_put(store, &entry.road);
    } else {
        return 0;
    }
    strcpy(action, action_name(entry.action));
    strcpy(id, entry.road.id);
    return 1;
}
