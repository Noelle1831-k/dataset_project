#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::initialize(int w, int h) {
    initialized = true;
    width = w;
    height = h;
    units.clear();
    totals = {SideTotal{}, SideTotal{}};
}

void Registry::add(const Unit &unit) {
    units[unit.id] = unit;
}

const Unit *Registry::get(const string &id) const {
    auto found = units.find(id);
    return found == units.end() ? nullptr : &found->second;
}

Unit *Registry::get(const string &id) {
    auto found = units.find(id);
    return found == units.end() ? nullptr : &found->second;
}

bool Registry::full() const {
    return static_cast<int>(units.size()) >= kMaxUnits;
}

int Registry::side_index(const string &side) const {
    if (side == "blue") {
        return 0;
    }
    if (side == "red") {
        return 1;
    }
    return -1;
}

string Registry::occupant_at(int x, int y, const string &exclude) const {
    for (const auto &entry : units) {
        const Unit &unit = entry.second;
        if (unit.active() && unit.id != exclude && unit.x == x && unit.y == y) {
            return unit.id;
        }
    }
    return "";
}

int Registry::active_count(const string &side) const {
    int count = 0;
    for (const auto &entry : units) {
        const Unit &unit = entry.second;
        if (unit.active() && (side.empty() || unit.side == side)) {
            count += 1;
        }
    }
    return count;
}

LeaderRow Registry::score_line(const string &side) const {
    LeaderRow row;
    int index = side_index(side);
    row.side = side;
    if (index >= 0) {
        row.score = totals[static_cast<size_t>(index)].score;
        row.kills = totals[static_cast<size_t>(index)].kills;
        row.damage = totals[static_cast<size_t>(index)].damage;
    }
    row.active = active_count(side);
    return row;
}

void Registry::restore(const Registry &snapshot) {
    *this = snapshot;
}
