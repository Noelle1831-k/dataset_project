#include "app.h"

void history_init(History *history) {
    history->items = NULL;
    history->count = 0;
    history->cap = 0;
    history->dropped = 0;
}

void history_free(History *history) {
    if (history->items != NULL) {
        free(history->items);
    }
    history->items = NULL;
    history->count = 0;
    history->cap = 0;
}

static int history_reserve(History *history, int needed) {
    if (history->cap >= needed) {
        return 1;
    }
    int cap = history->cap > 0 ? history->cap : 8;
    while (cap < needed) {
        cap = cap * 2;
    }
    Entry *grown = (Entry *)realloc(history->items, (size_t)cap * sizeof(Entry));
    if (grown == NULL) {
        return 0;
    }
    history->items = grown;
    history->cap = cap;
    return 1;
}

void history_push(History *history, const Entry *entry) {
    if (history->count >= MAX_DEPTH) {
        int tail = history->count - 1;
        if (tail > 0) {
            memmove(&history->items[0], &history->items[1],
                    (size_t)tail * sizeof(Entry));
        }
        history->count -= 1;
        history->dropped += 1;
    }
    if (!history_reserve(history, history->count + 1)) {
        return;
    }
    history->items[history->count] = *entry;
    history->count += 1;
}

const char *history_undo(History *history, Store *store) {
    if (history->count == 0) {
        return "ERR EMPTY";
    }
    Entry entry = history->items[history->count - 1];
    history->count -= 1;
    if (strcmp(entry.kind, "add") == 0) {
        Patient dropped;
        store_remove(store, entry.id, &dropped);
        return "";
    }
    if (strcmp(entry.kind, "del") == 0) {
        if (entry.has_record) {
            store_insert(store, &entry.record);
        }
        return "";
    }
    if (strcmp(entry.kind, "set") == 0) {
        Patient *current = store_get(store, entry.id);
        if (current == NULL || !entry.has_record) {
            return "ERR NOENT";
        }
        current->age = entry.record.age;
        current->adh = entry.record.adh;
        current->phy = entry.record.phy;
        current->fol = entry.record.fol;
        snprintf(current->name, (size_t)MAX_NAME, "%s", entry.record.name);
        snprintf(current->plan, (size_t)MAX_PLAN, "%s", entry.record.plan);
        return "";
    }
    return "ERR EMPTY";
}

int history_replay(History *history, Store *store, int times) {
    int applied = 0;
    while (applied < times) {
        const char *code = history_undo(history, store);
        if (code[0] != '\0') {
            break;
        }
        applied += 1;
    }
    return applied;
}
