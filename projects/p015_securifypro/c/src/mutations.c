#include "app.h"

const char *add_record(Store *store, History *history, const Record *record) {
    if (store_exists(store, record->id)) {
        return "DUP";
    }
    if (!store_add(store, record)) {
        return "INTERNAL";
    }
    if (!history_push(history, "ADD", record->id, NULL, record)) {
        return "INTERNAL";
    }
    return NULL;
}

const char *update_record(Store *store, History *history, const Record *record) {
    Record before;
    if (!store_get(store, record->id, &before)) {
        return "NOENT";
    }
    if (!store_update(store, record)) {
        return "NOENT";
    }
    if (!history_push(history, "UPDATE", record->id, &before, record)) {
        return "INTERNAL";
    }
    return NULL;
}

const char *delete_record(Store *store, History *history, int record_id) {
    Record before;
    if (!store_get(store, record_id, &before)) {
        return "NOENT";
    }
    if (!store_remove(store, record_id)) {
        return "NOENT";
    }
    if (!history_push(history, "DELETE", record_id, &before, NULL)) {
        return "INTERNAL";
    }
    return NULL;
}

const char *undo_last(Store *store, History *history, char *kind_out, size_t capacity) {
    Snapshot snapshot;
    if (!history_pop(history, &snapshot)) {
        return "EMPTY";
    }
    copy_text(kind_out, capacity, snapshot.kind);
    if (strcmp(snapshot.kind, "ADD") == 0) {
        store_remove(store, snapshot.id);
    } else if (strcmp(snapshot.kind, "UPDATE") == 0) {
        store_update(store, &snapshot.before);
    } else if (strcmp(snapshot.kind, "DELETE") == 0) {
        store_add(store, &snapshot.before);
    }
    return NULL;
}

int churn(Store *store, History *history, const Record *additions, int addition_count,
          const int *deletions, int deletion_count) {
    int changed = 0;
    int index = 0;
    while (index < addition_count) {
        if (add_record(store, history, &additions[index]) == NULL) {
            changed += 1;
        }
        index += 1;
    }
    index = 0;
    while (index < deletion_count) {
        if (delete_record(store, history, deletions[index]) == NULL) {
            changed += 1;
        }
        index += 1;
    }
    return changed;
}
