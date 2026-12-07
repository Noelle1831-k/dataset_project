#include "app.h"

char *op_add(Store *store, History *history, const char *name, long long size,
             const char *folder, char *out) {
    if (store_is_full(store)) {
        strcpy(out, "ERR LIMIT");
        return out;
    }
    if (store_has_key(store, name, folder)) {
        strcpy(out, "ERR DUPLICATE");
        return out;
    }
    int eid = store_create(store, name, size, folder);
    HistoryRecord record;
    strcpy(record.kind, "ADD");
    record.eid = eid;
    record.size = size;
    snprintf(record.name, sizeof(record.name), "%s", name);
    snprintf(record.folder, sizeof(record.folder), "%s", folder);
    history_push(history, &record);
    snprintf(out, LINE_MAX, "OK %d", eid);
    return out;
}

char *op_update(Store *store, History *history, int eid, long long size, char *out) {
    int index = store_find(store, eid);
    if (index < 0) {
        strcpy(out, "ERR NOTFOUND");
        return out;
    }
    long long previous = store->entries[index].size;
    store_set_size(store, eid, size);
    HistoryRecord record;
    strcpy(record.kind, "UPD");
    record.eid = eid;
    record.size = previous;
    record.name[0] = '\0';
    record.folder[0] = '\0';
    history_push(history, &record);
    snprintf(out, LINE_MAX, "OK %d %lld", eid, size);
    return out;
}

char *op_delete(Store *store, History *history, int eid, char *out) {
    int index = store_find(store, eid);
    if (index < 0) {
        strcpy(out, "ERR NOTFOUND");
        return out;
    }
    const Entry *entry = &store->entries[index];
    HistoryRecord record;
    strcpy(record.kind, "DEL");
    record.eid = eid;
    record.size = entry->size;
    snprintf(record.name, sizeof(record.name), "%s", entry->name);
    snprintf(record.folder, sizeof(record.folder), "%s", entry->folder);
    store_remove(store, eid);
    history_push(history, &record);
    snprintf(out, LINE_MAX, "OK %d", eid);
    return out;
}
