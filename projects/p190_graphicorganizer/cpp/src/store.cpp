#include "app.hpp"

bool Store::has(const std::string &ident) const {
    return items.find(ident) != items.end();
}

const Item *Store::get(const std::string &ident) const {
    std::map<std::string, Item>::const_iterator found = items.find(ident);
    if (found == items.end()) {
        return nullptr;
    }
    return &found->second;
}

void Store::put(const Item &item) {
    items[item.id] = item;
}

void Store::remove(const std::string &ident) {
    items.erase(ident);
}

long long Store::count() const {
    return static_cast<long long>(items.size());
}

std::vector<Item> Store::ordered() const {
    std::vector<Item> result;
    for (std::map<std::string, Item>::const_iterator it = items.begin();
         it != items.end(); ++it) {
        result.push_back(it->second);
    }
    std::sort(result.begin(), result.end(), [](const Item &first, const Item &second) {
        if (first.layer != second.layer) {
            return first.layer < second.layer;
        }
        return first.id < second.id;
    });
    return result;
}

std::vector<std::pair<long long, long long>> Store::layers() const {
    std::map<long long, long long> counts;
    for (std::map<std::string, Item>::const_iterator it = items.begin();
         it != items.end(); ++it) {
        counts[it->second.layer] += 1;
    }
    std::vector<std::pair<long long, long long>> result;
    for (std::map<long long, long long>::const_iterator it = counts.begin();
         it != counts.end(); ++it) {
        result.push_back(std::make_pair(it->first, it->second));
    }
    return result;
}
