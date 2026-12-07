#include "app.hpp"

#include <string>

std::string opAdd(Store &store, History &history, const std::string &name,
                  long long size, const std::string &folder) {
    if (store.isFull()) {
        return "ERR LIMIT";
    }
    if (store.hasKey(name, folder)) {
        return "ERR DUPLICATE";
    }
    Entry entry = store.create(name, size, folder);
    HistoryRecord record{"ADD", entry.eid, entry.size, entry.name, entry.folder};
    history.push(record);
    return "OK " + std::to_string(entry.eid);
}

std::string opUpdate(Store &store, History &history, int eid, long long size) {
    Entry *entry = store.get(eid);
    if (entry == nullptr) {
        return "ERR NOTFOUND";
    }
    long long previous = entry->size;
    store.setSize(eid, size);
    HistoryRecord record{"UPD", eid, previous, "", ""};
    history.push(record);
    return "OK " + std::to_string(eid) + " " + std::to_string(size);
}

std::string opDelete(Store &store, History &history, int eid) {
    Entry *entry = store.get(eid);
    if (entry == nullptr) {
        return "ERR NOTFOUND";
    }
    HistoryRecord record{"DEL", entry->eid, entry->size, entry->name, entry->folder};
    store.remove(eid);
    history.push(record);
    return "OK " + std::to_string(eid);
}
