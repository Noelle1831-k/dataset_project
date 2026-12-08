#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::reset() { items.clear(); }

bool Registry::add(const Unit &unit) {
    if (items.count(unit.uid)) return false;
    items.emplace(unit.uid, unit);
    return true;
}

Unit *Registry::get(const string &uid) {
    auto found = items.find(uid);
    return found == items.end() ? nullptr : &found->second;
}

bool Registry::remove(const string &uid) { return items.erase(uid) > 0; }

vector<Unit> Registry::all() const {
    vector<Unit> rows;
    rows.reserve(items.size());
    for (const auto &entry : items) rows.push_back(entry.second);
    sort(rows.begin(), rows.end(), [](const Unit &left, const Unit &right) { return left.uid < right.uid; });
    return rows;
}

Snapshot Registry::capture() const {
    Snapshot snapshot;
    for (const auto &entry : items) snapshot.units.emplace(entry.first, entry.second.clone());
    return snapshot;
}

void Registry::restore(const Snapshot &snapshot) {
    items.clear();
    for (const auto &entry : snapshot.units) items.emplace(entry.first, entry.second.clone());
}

int Registry::count() const { return static_cast<int>(items.size()); }

int Registry::count_side(const string &side, bool active_only) const {
    int total = 0;
    for (const auto &entry : items) {
        const Unit &unit = entry.second;
        if (unit.side == side && (!active_only || unit.hp > 0)) ++total;
    }
    return total;
}
