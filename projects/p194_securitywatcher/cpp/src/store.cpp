#include "app.hpp"

Item *Store::find(const std::string &id) {
    std::map<std::string, Item>::iterator it = items.find(id);
    if (it == items.end()) {
        return 0;
    }
    return &it->second;
}

void Store::insert(const Item &item) {
    items[item.id] = item;
}

bool Store::erase(const std::string &id) {
    std::map<std::string, Item>::iterator it = items.find(id);
    if (it == items.end()) {
        return false;
    }
    items.erase(it);
    return true;
}

std::vector<std::string> Store::ordered_ids() const {
    std::vector<std::string> keys;
    for (std::map<std::string, Item>::const_iterator it = items.begin();
         it != items.end(); ++it) {
        keys.push_back(it->first);
    }
    return keys;
}

std::vector<Item *> Store::select(const std::string &status) {
    std::vector<Item *> rows;
    for (std::map<std::string, Item>::iterator it = items.begin();
         it != items.end(); ++it) {
        if (status == "ALL" || it->second.status == status) {
            rows.push_back(&it->second);
        }
    }
    return rows;
}

std::vector<Item *> Store::active() {
    std::vector<Item *> rows;
    for (std::map<std::string, Item>::iterator it = items.begin();
         it != items.end(); ++it) {
        if (it->second.status != "removed") {
            rows.push_back(&it->second);
        }
    }
    return rows;
}

int Store::size() const {
    return static_cast<int>(items.size());
}

Tally Store::counts() const {
    Tally tally;
    tally.open_count = 0;
    tally.quarantined_count = 0;
    tally.removed_count = 0;
    for (std::map<std::string, Item>::const_iterator it = items.begin();
         it != items.end(); ++it) {
        if (it->second.status == "open") {
            tally.open_count += 1;
        } else if (it->second.status == "quarantined") {
            tally.quarantined_count += 1;
        } else if (it->second.status == "removed") {
            tally.removed_count += 1;
        }
    }
    return tally;
}
