#include "app.h"

static Strategy strategy_from_snapshot(const Snapshot *snap) {
    Strategy strat;
    strat.sid = snap->sid;
    strncpy(strat.name, snap->name, NAME_MAX);
    strat.name[NAME_MAX] = '\0';
    strat.lane = snap->lane;
    strat.power = snap->power;
    strat.games = snap->games;
    strat.wins = snap->wins;
    strat.turns = snap->turns;
    return strat;
}

void history_clear(History *history) {
    history->count = 0;
}

int history_push(History *history, char kind, const Snapshot *snap) {
    if (history->count >= MAX_HISTORY) {
        for (int i = 0; i + 1 < history->count; i += 1) {
            history->entries[i] = history->entries[i + 1];
        }
        history->count -= 1;
    }
    HistoryEntry *entry = &history->entries[history->count];
    entry->kind = kind;
    entry->snap = *snap;
    history->count += 1;
    return history->count;
}

int history_undo(History *history, int steps, Store *store) {
    int applied = 0;
    while (applied < steps && history->count > 0) {
        HistoryEntry entry = history->entries[history->count - 1];
        history->count -= 1;
        if (entry.kind == 'A') {
            store_remove(store, entry.snap.sid);
        } else {
            Strategy *existing = store_find(store, entry.snap.sid);
            if (existing == NULL) {
                Strategy fresh = strategy_from_snapshot(&entry.snap);
                store_insert(store, &fresh);
            } else {
                existing->lane = entry.snap.lane;
                existing->power = entry.snap.power;
                existing->games = entry.snap.games;
                existing->wins = entry.snap.wins;
                existing->turns = entry.snap.turns;
            }
        }
        applied += 1;
    }
    return applied;
}
