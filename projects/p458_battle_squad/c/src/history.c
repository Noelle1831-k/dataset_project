#include "app.h"

void history_clear(History *history) {
    history->count = 0;
}

static void history_make_room(History *history) {
    if (history->count < HISTORY_CAP) {
        return;
    }
    size_t size = (size_t)(HISTORY_CAP - 1) * sizeof(HistoryEntry);
    memmove(&history->entries[0], &history->entries[1], size);
    history->count = HISTORY_CAP - 1;
}

void history_record_recruit(History *history, int uid) {
    history_make_room(history);
    HistoryEntry *entry = &history->entries[history->count];
    entry->kind = HISTORY_RECRUIT;
    entry->uid = uid;
    entry->role = ROLE_TANK;
    entry->power = 0;
    entry->armor = 0;
    entry->hp = 0;
    entry->deployed = 0;
    history->count += 1;
}

void history_record_dismiss(History *history, const Unit *unit) {
    history_make_room(history);
    HistoryEntry *entry = &history->entries[history->count];
    entry->kind = HISTORY_DISMISS;
    entry->uid = unit->uid;
    entry->role = unit->role;
    entry->power = unit->power;
    entry->armor = unit->armor;
    entry->hp = unit->hp;
    entry->deployed = unit->deployed;
    history->count += 1;
}

void history_record_deploy(History *history, int uid) {
    history_make_room(history);
    HistoryEntry *entry = &history->entries[history->count];
    entry->kind = HISTORY_DEPLOY;
    entry->uid = uid;
    entry->role = ROLE_TANK;
    entry->power = 0;
    entry->armor = 0;
    entry->hp = 0;
    entry->deployed = 0;
    history->count += 1;
}

int history_undo(History *history, State *state, int *kind, int *uid) {
    if (history->count == 0) {
        return 0;
    }
    history->count -= 1;
    HistoryEntry entry = history->entries[history->count];
    *kind = entry.kind;
    *uid = entry.uid;
    if (entry.kind == HISTORY_RECRUIT) {
        Unit removed;
        store_remove(state, entry.uid, &removed);
        return 1;
    }
    if (entry.kind == HISTORY_DISMISS) {
        Unit unit;
        unit.uid = entry.uid;
        unit.role = entry.role;
        unit.power = entry.power;
        unit.armor = entry.armor;
        unit.hp = entry.hp;
        unit.deployed = entry.deployed;
        store_restore(state, &unit);
        return 1;
    }
    if (entry.kind == HISTORY_DEPLOY) {
        Unit *unit = store_find(state, entry.uid);
        if (unit != NULL) {
            unit->deployed = 0;
        }
        return 1;
    }
    return 0;
}

const char *history_kind_name(int kind) {
    if (kind == HISTORY_RECRUIT) {
        return "RECRUIT";
    }
    if (kind == HISTORY_DISMISS) {
        return "DISMISS";
    }
    if (kind == HISTORY_DEPLOY) {
        return "DEPLOY";
    }
    return "UNKNOWN";
}
