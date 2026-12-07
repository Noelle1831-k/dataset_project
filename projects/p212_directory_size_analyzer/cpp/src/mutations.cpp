#include "app.hpp"

std::string apply_add(Store &store, History &journal, long long id, const std::string &name, long long size,
                      const std::string &owner, int depth) {
    if (store_has(store, id)) {
        return "ERR DUP_ID";
    }
    if (store_is_full(store)) {
        return "ERR CAPACITY";
    }
    Dir record(id, name, size, owner, depth);
    store_insert(store, record);
    HistoryEntry entry;
    entry.kind = "ADD";
    entry.id = id;
    history_push(journal, entry);
    return "OK ADDED " + std::to_string(id);
}

std::string apply_update(Store &store, History &journal, long long id, long long size) {
    Dir *record = store_find_mut(store, id);
    if (record == NULL) {
        return "ERR NOT_FOUND";
    }
    long long previous = record->size;
    record->size = size;
    HistoryEntry entry;
    entry.kind = "UPDATE";
    entry.id = id;
    entry.before = previous;
    history_push(journal, entry);
    return "OK UPDATED " + std::to_string(id) + " " + std::to_string(previous) + " " + std::to_string(size);
}

std::string apply_delete(Store &store, History &journal, long long id) {
    const Dir *record = store_find(store, id);
    if (record == NULL) {
        return "ERR NOT_FOUND";
    }
    HistoryEntry entry;
    entry.kind = "DEL";
    entry.id = id;
    entry.records.push_back(*record);
    if (!store_drop(store, id)) {
        return "ERR NOT_FOUND";
    }
    history_push(journal, entry);
    return "OK DELETED " + std::to_string(id);
}

std::string apply_purge(Store &store, History &journal, const std::string &owner) {
    std::vector<Dir> victims = store_owner_index(store, owner);
    if (victims.empty()) {
        return "ERR NOT_FOUND";
    }
    HistoryEntry entry;
    entry.kind = "PURGE";
    entry.owner = owner;
    size_t index = 0;
    while (index < victims.size()) {
        entry.records.push_back(victims[index]);
        index += 1;
    }
    for (size_t position = 0; position < victims.size(); position += 1) {
        store_drop(store, victims[position].id);
    }
    history_push(journal, entry);
    return "OK PURGED " + owner + " " + std::to_string(victims.size());
}
