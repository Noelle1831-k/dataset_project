#include "app.h"

void history_init(History *history) {
    history->records = (HistoryRecord *)malloc(sizeof(HistoryRecord) * HISTORY_LIMIT);
    history->count = 0;
    history->ops_total = 0;
}

void history_free(History *history) {
    if (history->records != NULL) {
        free(history->records);
        history->records = NULL;
    }
    history->count = 0;
}

void history_push(History *history, const HistoryRecord *record) {
    if (history->count >= HISTORY_LIMIT) {
        for (int i = 0; i < history->count - 1; ++i) {
            history->records[i] = history->records[i + 1];
        }
        history->count -= 1;
    }
    history->records[history->count] = *record;
    history->count += 1;
    history->ops_total += 1;
}

int history_depth(const History *history) {
    return history->count;
}

int history_undo(History *history, Store *store, int count) {
    int applied = 0;
    while (applied < count && history->count > 0) {
        history->count -= 1;
        HistoryRecord record = history->records[history->count];
        if (strcmp(record.kind, "ADD") == 0) {
            store_remove(store, record.eid);
            store_reclaim(store, record.eid);
        } else if (strcmp(record.kind, "UPD") == 0) {
            store_set_size(store, record.eid, record.size);
        } else if (strcmp(record.kind, "DEL") == 0) {
            Entry entry;
            entry.eid = record.eid;
            entry.size = record.size;
            snprintf(entry.name, sizeof(entry.name), "%s", record.name);
            snprintf(entry.folder, sizeof(entry.folder), "%s", record.folder);
            store_restore(store, &entry);
        }
        applied += 1;
    }
    return applied;
}

char *op_undo(Store *store, History *history, int count, char *out) {
    if (history_depth(history) == 0) {
        strcpy(out, "ERR NOTHING");
        return out;
    }
    int applied = history_undo(history, store, count);
    snprintf(out, LINE_MAX, "OK %d", applied);
    return out;
}
