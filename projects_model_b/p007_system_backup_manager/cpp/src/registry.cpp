#include "common.hpp"

namespace engine {

bool Registry::has(const std::string &ident) const {
    return items.find(ident) != items.end();
}

const Archive *Registry::find(const std::string &ident) const {
    auto it = items.find(ident);
    return it == items.end() ? nullptr : &it->second;
}

void Registry::add(const Archive &archive) {
    items[archive.ident] = archive;
}

bool Registry::remove(const std::string &ident) {
    auto it = items.find(ident);
    if (it == items.end()) {
        return false;
    }
    items.erase(it);
    return true;
}

std::size_t Registry::count() const {
    return items.size();
}

std::vector<std::string> Registry::ids() const {
    std::vector<std::string> keys;
    keys.reserve(items.size());
    for (const auto &pair : items) {
        keys.push_back(pair.first);
    }
    std::sort(keys.begin(), keys.end());
    return keys;
}

std::vector<Archive> Registry::all_items() const {
    std::vector<Archive> rows;
    for (const std::string &key : ids()) {
        rows.push_back(items.at(key));
    }
    return rows;
}

i64 Registry::total_size() const {
    i64 total = 0;
    for (const auto &pair : items) {
        total += pair.second.size;
    }
    return total;
}

i64 Registry::total_units() const {
    i64 total = 0;
    for (const auto &pair : items) {
        total += effective_mb(pair.second);
    }
    return total;
}

std::map<std::string, Archive> Registry::snapshot() const {
    std::map<std::string, Archive> state;
    for (const auto &pair : items) {
        state[pair.first] = pair.second;
    }
    return state;
}

void Registry::load(const std::map<std::string, Archive> &state) {
    items.clear();
    for (const auto &pair : state) {
        items[pair.first] = pair.second;
    }
}

}  // namespace engine
