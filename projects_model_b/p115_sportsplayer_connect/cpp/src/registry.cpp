#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::add(const Athlete& athlete) {
    if (items.find(athlete.id) != items.end()) {
        return false;
    }
    items[athlete.id] = athlete;
    return true;
}

Athlete* Registry::get(i64 aid) {
    auto found = items.find(aid);
    return found == items.end() ? nullptr : &found->second;
}

const Athlete* Registry::get(i64 aid) const {
    auto found = items.find(aid);
    return found == items.end() ? nullptr : &found->second;
}

bool Registry::remove(i64 aid) {
    if (items.find(aid) == items.end()) {
        return false;
    }
    items.erase(aid);
    return true;
}

vector<Athlete> Registry::all() const {
    vector<Athlete> rows;
    for (const auto& entry : items) {
        rows.push_back(entry.second);
    }
    return rows;
}

int Registry::count() const {
    return static_cast<int>(items.size());
}

i64 Registry::total_matches() const {
    i64 total = 0;
    for (const auto& entry : items) {
        total += entry.second.matches;
    }
    return total;
}

int Registry::sports_count() const {
    set<string> seen;
    for (const auto& entry : items) {
        seen.insert(entry.second.sport);
    }
    return static_cast<int>(seen.size());
}

map<i64, Athlete> Registry::snapshot() const {
    return items;
}

void Registry::restore(const map<i64, Athlete>& state) {
    items = state;
}
