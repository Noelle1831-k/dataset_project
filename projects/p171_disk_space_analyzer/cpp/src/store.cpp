#include "app.hpp"

#include <algorithm>

Store::Store() {
    nextId = 1;
    touched = 0;
}

int Store::count() const {
    return static_cast<int>(order.size());
}

bool Store::isFull() const {
    return static_cast<int>(order.size()) >= kCapacity;
}

std::string Store::keyFor(const std::string &name, const std::string &folder) const {
    return folder + "/" + name;
}

bool Store::hasKey(const std::string &name, const std::string &folder) const {
    return keys.find(keyFor(name, folder)) != keys.end();
}

int Store::allocateId() {
    int eid = nextId;
    nextId = eid + 1;
    return eid;
}

void Store::insert(const Entry &entry) {
    entries[entry.eid] = entry;
    order.push_back(entry.eid);
    keys[keyFor(entry.name, entry.folder)] = entry.eid;
    touched += 1;
}

Entry Store::create(const std::string &name, long long size, const std::string &folder) {
    int eid = allocateId();
    Entry entry{eid, size, name, folder};
    insert(entry);
    return entry;
}

Entry *Store::get(int eid) {
    std::map<int, Entry>::iterator it = entries.find(eid);
    if (it == entries.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Store::remove(int eid) {
    std::map<int, Entry>::iterator it = entries.find(eid);
    if (it == entries.end()) {
        return false;
    }
    std::string key = keyFor(it->second.name, it->second.folder);
    entries.erase(it);
    std::vector<int>::iterator pos = std::find(order.begin(), order.end(), eid);
    if (pos != order.end()) {
        order.erase(pos);
    }
    keys.erase(key);
    touched += 1;
    return true;
}

bool Store::restore(const Entry &entry) {
    if (hasKey(entry.name, entry.folder)) {
        return false;
    }
    insert(entry);
    return true;
}

bool Store::setSize(int eid, long long size) {
    Entry *entry = get(eid);
    if (entry == nullptr) {
        return false;
    }
    entry->size = size;
    touched += 1;
    return true;
}

void Store::reclaim(int eid) {
    if (nextId == eid + 1) {
        nextId = eid;
    }
}

std::vector<Entry> Store::live() const {
    std::vector<Entry> rows;
    for (std::size_t i = 0; i < order.size(); ++i) {
        std::map<int, Entry>::const_iterator it = entries.find(order[i]);
        if (it != entries.end()) {
            rows.push_back(it->second);
        }
    }
    return rows;
}
