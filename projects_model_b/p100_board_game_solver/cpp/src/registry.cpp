#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::clear() {
    units_.clear();
}

bool Registry::add(const Unit& unit) {
    if (units_.find(unit.uid) != units_.end() || units_.size() >= 64) {
        return false;
    }
    units_.emplace(unit.uid, unit);
    return true;
}

Unit* Registry::get(const string& uid) {
    auto found = units_.find(uid);
    return found == units_.end() ? nullptr : &found->second;
}

const Unit* Registry::get(const string& uid) const {
    auto found = units_.find(uid);
    return found == units_.end() ? nullptr : &found->second;
}

vector<Unit> Registry::ordered() const {
    vector<Unit> result;
    result.reserve(units_.size());
    for (const auto& entry : units_) {
        result.push_back(entry.second);
    }
    sort(result.begin(), result.end(), [](const Unit& left, const Unit& right) {
        return left.uid < right.uid;
    });
    return result;
}

bool Registry::occupied(i64 r, i64 c, const string& ignore) const {
    for (const auto& entry : units_) {
        const Unit& unit = entry.second;
        if (unit.uid != ignore && unit.r == r && unit.c == c) {
            return true;
        }
    }
    return false;
}

vector<Unit> Registry::snapshot() const {
    return ordered();
}

void Registry::restore(const vector<Unit>& rows) {
    units_.clear();
    for (const Unit& unit : rows) {
        units_.emplace(unit.uid, unit);
    }
}

size_t Registry::size() const {
    return units_.size();
}

size_t Registry::team_count(const string& team) const {
    size_t total = 0;
    for (const auto& entry : units_) {
        if (entry.second.team == team) {
            total += 1;
        }
    }
    return total;
}
