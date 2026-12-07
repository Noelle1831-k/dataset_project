#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::clear() {
    by_id.clear();
}

bool Registry::has(i64 id) const {
    return by_id.find(id) != by_id.end();
}

bool Registry::add(const Sighting &item) {
    return by_id.emplace(item.id, item).second;
}

Sighting *Registry::get(i64 id) {
    auto found = by_id.find(id);
    return found == by_id.end() ? nullptr : &found->second;
}

vector<Sighting> Registry::all() const {
    vector<Sighting> items;
    for (const auto &entry : by_id) items.push_back(entry.second);
    return items;
}

i64 Registry::count() const {
    return static_cast<i64>(by_id.size());
}

i64 Registry::total_value() const {
    i64 total = 0;
    for (const auto &entry : by_id) total += entry.second.value();
    return total;
}

i64 Registry::conserved_count() const {
    i64 total = 0;
    for (const auto &entry : by_id) {
        if (entry.second.conservation > 0) ++total;
    }
    return total;
}

i64 Registry::photographed_count() const {
    i64 total = 0;
    for (const auto &entry : by_id) {
        if (entry.second.photos > 0) ++total;
    }
    return total;
}

vector<Sighting> Registry::to_state() const {
    return all();
}

void Registry::restore(const vector<Sighting> &states) {
    by_id.clear();
    for (const Sighting &item : states) by_id[item.id] = item;
}
