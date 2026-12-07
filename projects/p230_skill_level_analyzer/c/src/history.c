#include "app.h"

void history_clear(History *history) {
    history->count = 0;
}

int history_empty(const History *history) {
    return history->count == 0;
}

int history_full(const History *history) {
    return history->count >= MAX_HISTORY;
}

int history_depth(const History *history) {
    return history->count;
}

static int history_push(History *history, const char *kind, const Skill *skill) {
    if (history_full(history)) {
        return 0;
    }
    HistoryEntry *slot = &history->entries[history->count];
    snprintf(slot->kind, sizeof(slot->kind), "%s", kind);
    slot->snapshot = *skill;
    history->count += 1;
    return 1;
}

int history_record_add(History *history, const Skill *skill) {
    return history_push(history, "ADD", skill);
}

int history_record_update(History *history, const Skill *snapshot) {
    return history_push(history, "UPDATE", snapshot);
}

int history_record_delete(History *history, const Skill *snapshot) {
    return history_push(history, "DEL", snapshot);
}

int history_undo(History *history, Store *store, char kind[8], int *skill_id) {
    if (history_empty(history)) {
        return 0;
    }
    history->count -= 1;
    HistoryEntry entry = history->entries[history->count];
    snprintf(kind, 8, "%s", entry.kind);
    *skill_id = entry.snapshot.id;
    if (strcmp(entry.kind, "ADD") == 0) {
        Skill discarded;
        store_remove(store, entry.snapshot.id, &discarded);
    } else if (strcmp(entry.kind, "UPDATE") == 0) {
        store_replace(store, &entry.snapshot);
    } else {
        store_insert(store, &entry.snapshot);
    }
    return 1;
}
