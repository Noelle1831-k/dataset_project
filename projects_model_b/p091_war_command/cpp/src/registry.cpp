// Map-backed unit repository and aggregate campaign counters.
#include "common.hpp"

namespace engine {
using namespace std;

void Registry::clear() {
    units_.clear();
}

bool Registry::add(const Unit &unit) {
    if (units_.count(unit.uid) != 0) {
        return false;
    }
    units_[unit.uid] = unit;
    return true;
}

Unit *Registry::find(const string &uid) {
    auto it = units_.find(uid);
    return it == units_.end() ? nullptr : &it->second;
}

const Unit *Registry::find(const string &uid) const {
    auto it = units_.find(uid);
    return it == units_.end() ? nullptr : &it->second;
}

bool Registry::remove(const string &uid) {
    return units_.erase(uid) > 0;
}

vector<const Unit *> Registry::all() const {
    vector<const Unit *> result;
    for (const auto &entry : units_) {
        result.push_back(&entry.second);
    }
    return result;
}

i64 Registry::count() const {
    return static_cast<i64>(units_.size());
}

i64 Registry::total_upkeep() const {
    i64 total = 0;
    for (const auto &entry : units_) {
        total += entry.second.upkeep;
    }
    return total;
}

i64 Registry::total_power() const {
    i64 total = 0;
    for (const auto &entry : units_) {
        total += entry.second.power;
    }
    return total;
}

i64 Registry::count_status(Posture status) const {
    i64 total = 0;
    for (const auto &entry : units_) {
        if (entry.second.status == status) {
            total += 1;
        }
    }
    return total;
}

map<string, i64> Registry::status_counts() const {
    map<string, i64> counts;
    counts[GARRISON] = count_status(Posture::Garrison);
    counts[MARCHING] = count_status(Posture::Marching);
    counts[FORTIFIED] = count_status(Posture::Fortified);
    counts[ENGAGED] = count_status(Posture::Engaged);
    return counts;
}

map<string, Unit> Registry::snapshot() const {
    return units_;
}

void Registry::restore(const map<string, Unit> &saved) {
    units_ = saved;
}
}  // namespace engine
