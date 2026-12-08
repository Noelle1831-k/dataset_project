#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::contains(const string &ident) const {
    return items_.find(ident) != items_.end();
}

Entry *Registry::get(const string &ident) {
    auto it = items_.find(ident);
    return it == items_.end() ? nullptr : &it->second;
}

const Entry *Registry::get(const string &ident) const {
    auto it = items_.find(ident);
    return it == items_.end() ? nullptr : &it->second;
}

bool Registry::add(const Entry &entry) {
    if (contains(entry.ident)) return false;
    items_.emplace(entry.ident, entry);
    return true;
}

bool Registry::remove(const string &ident) {
    auto it = items_.find(ident);
    if (it == items_.end() || !it->second.active) return false;
    it->second.active = false;
    return true;
}

vector<Entry> Registry::all() const {
    vector<Entry> rows;
    for (const auto &pair : items_) rows.push_back(pair.second);
    return rows;
}

vector<Entry> Registry::active() const {
    vector<Entry> rows;
    for (const auto &pair : items_) {
        if (pair.second.active) rows.push_back(pair.second);
    }
    return rows;
}

pair<i64, i64> Registry::counters() const {
    i64 active_count = 0;
    i64 blocked_count = 0;
    for (const auto &pair : items_) {
        if (!pair.second.active) continue;
        active_count += 1;
        if (pair.second.blocked()) blocked_count += 1;
    }
    return {active_count, blocked_count};
}

vector<Entry> Registry::snapshot() const {
    vector<Entry> rows;
    for (const auto &pair : items_) rows.push_back(pair.second.clone());
    return rows;
}

void Registry::restore(const vector<Entry> &state) {
    items_.clear();
    for (const Entry &entry : state) items_.emplace(entry.ident, entry.clone());
}
