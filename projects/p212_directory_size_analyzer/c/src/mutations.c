#include "app.h"

void apply_add(Store *store, History *journal, long long id, const char *name, long long size, const char *owner,
               int depth, char *out, int cap) {
    if (store_has(store, id)) {
        snprintf(out, (size_t)cap, "ERR DUP_ID");
        return;
    }
    if (store_is_full(store)) {
        snprintf(out, (size_t)cap, "ERR CAPACITY");
        return;
    }
    Dir record;
    record.id = id;
    snprintf(record.name, NAME_TOTAL, "%s", name);
    record.size = size;
    snprintf(record.owner, OWNER_TOTAL, "%s", owner);
    record.depth = depth;
    if (!store_insert(store, &record)) {
        snprintf(out, (size_t)cap, "ERR CAPACITY");
        return;
    }
    HistoryEntry entry;
    entry.kind = KIND_ADD;
    entry.id = id;
    entry.before = 0;
    snprintf(entry.owner, OWNER_TOTAL, "%s", owner);
    entry.count = 0;
    history_push(journal, &entry);
    snprintf(out, (size_t)cap, "OK ADDED %lld", id);
}

void apply_update(Store *store, History *journal, long long id, long long size, char *out, int cap) {
    Dir *record = store_find(store, id);
    if (record == NULL) {
        snprintf(out, (size_t)cap, "ERR NOT_FOUND");
        return;
    }
    long long previous = record->size;
    record->size = size;
    HistoryEntry entry;
    entry.kind = KIND_UPDATE;
    entry.id = id;
    entry.before = previous;
    snprintf(entry.owner, OWNER_TOTAL, "%s", record->owner);
    entry.count = 0;
    history_push(journal, &entry);
    snprintf(out, (size_t)cap, "OK UPDATED %lld %lld %lld", id, previous, size);
}

void apply_delete(Store *store, History *journal, long long id, char *out, int cap) {
    const Dir *record = store_find_const(store, id);
    if (record == NULL) {
        snprintf(out, (size_t)cap, "ERR NOT_FOUND");
        return;
    }
    HistoryEntry entry;
    entry.kind = KIND_DEL;
    entry.id = id;
    entry.before = record->size;
    snprintf(entry.owner, OWNER_TOTAL, "%s", record->owner);
    entry.records[0] = *record;
    entry.count = 1;
    if (!store_drop(store, id)) {
        snprintf(out, (size_t)cap, "ERR NOT_FOUND");
        return;
    }
    history_push(journal, &entry);
    snprintf(out, (size_t)cap, "OK DELETED %lld", id);
}

void apply_purge(Store *store, History *journal, const char *owner, char *out, int cap) {
    HistoryEntry entry;
    entry.kind = KIND_PURGE;
    entry.id = 0;
    entry.before = 0;
    snprintf(entry.owner, OWNER_TOTAL, "%s", owner);
    entry.count = store_owner_index(store, owner, entry.records);
    if (entry.count == 0) {
        snprintf(out, (size_t)cap, "ERR NOT_FOUND");
        return;
    }
    int index = 0;
    while (index < entry.count) {
        store_drop(store, entry.records[index].id);
        index += 1;
    }
    history_push(journal, &entry);
    snprintf(out, (size_t)cap, "OK PURGED %s %d", owner, entry.count);
}
