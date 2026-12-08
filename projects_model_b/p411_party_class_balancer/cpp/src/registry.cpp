#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

const CharacterClass *Registry::find(const string &id) const {
    auto found = items.find(id);
    return found == items.end() ? nullptr : &found->second;
}

bool Registry::add(const CharacterClass &entry) {
    if (items.count(entry.id) != 0) {
        return false;
    }
    items[entry.id] = entry;
    return true;
}

bool Registry::erase(const string &id) {
    return items.erase(id) > 0;
}

bool Registry::replace(const CharacterClass &entry) {
    auto found = items.find(entry.id);
    if (found == items.end()) {
        return false;
    }
    found->second = entry;
    return true;
}

vector<CharacterClass> Registry::all_items() const {
    vector<CharacterClass> result;
    result.reserve(items.size());
    for (const auto &pair : items) {
        result.push_back(pair.second);
    }
    return result;
}

vector<CharacterClass> Registry::snapshot() const {
    return all_items();
}

void Registry::restore(const vector<CharacterClass> &state) {
    items.clear();
    for (const auto &entry : state) {
        items[entry.id] = entry;
    }
}

size_t Registry::count() const {
    return items.size();
}

map<string, i64> Registry::role_counts() const {
    map<string, i64> counts;
    for (const auto &role : dom::role_order()) {
        counts[role] = 0;
    }
    for (const auto &pair : items) {
        counts[pair.second.role] += 1;
    }
    return counts;
}

} // namespace engine
