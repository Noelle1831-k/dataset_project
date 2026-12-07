#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

static void history_push(History *history, const HistoryEntry *entry) {
    if (history->count >= HISTORY_LIMIT) {
        int index = 1;
        while (index < history->count) {
            history->entries[index - 1] = history->entries[index];
            index += 1;
        }
        history->count -= 1;
    }
    history->entries[history->count] = *entry;
    history->count += 1;
}

void history_record_add(History *history, const char *ident) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.action = ACT_ADD;
    snprintf(entry.ident, sizeof(entry.ident), "%s", ident);
    history_push(history, &entry);
}

void history_record_update(History *history, const char *ident, const char *field, int old_value) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.action = ACT_UPDATE;
    snprintf(entry.ident, sizeof(entry.ident), "%s", ident);
    snprintf(entry.field, sizeof(entry.field), "%s", field);
    entry.old_value = old_value;
    history_push(history, &entry);
}

void history_record_delete(History *history, const Item *item) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.action = ACT_DEL;
    entry.snapshot = *item;
    snprintf(entry.ident, sizeof(entry.ident), "%s", item->ident);
    history_push(history, &entry);
}

bool history_undo(History *history, Store *store, int *action, char *ident) {
    if (history->count <= 0) {
        return false;
    }
    history->count -= 1;
    HistoryEntry entry = history->entries[history->count];
    *action = entry.action;
    snprintf(ident, MAX_ID_LEN + 1, "%s", entry.ident);
    if (entry.action == ACT_ADD) {
        Item discarded;
        store_erase(store, entry.ident, &discarded);
    } else if (entry.action == ACT_DEL) {
        store_insert(store, &entry.snapshot);
    } else if (entry.action == ACT_UPDATE) {
        Item *target = store_get(store, entry.ident);
        if (target != NULL) {
            if (strcmp(entry.field, "loc") == 0) {
                target->loc = entry.old_value;
            } else if (strcmp(entry.field, "cx") == 0) {
                target->cx = entry.old_value;
            } else if (strcmp(entry.field, "dup") == 0) {
                target->dup = entry.old_value;
            } else if (strcmp(entry.field, "cov") == 0) {
                target->cov = entry.old_value;
            } else if (strcmp(entry.field, "style") == 0) {
                target->style = entry.old_value;
            }
        }
    }
    return true;
}
