#include "common.hpp"

namespace engine {
using namespace std;

Registry::Registry(i64 capacity) : capacity_(capacity) {}

void Registry::reset(i64 nextCapacity) {
    capacity_ = nextCapacity;
    units_.clear();
}

Unit *Registry::get(const string &eid) {
    auto it = units_.find(eid);
    return it == units_.end() ? nullptr : &it->second;
}

bool Registry::add(const Unit &unit) {
    if (static_cast<i64>(units_.size()) >= capacity_) {
        return false;
    }
    units_[unit.eid] = unit;
    return true;
}

bool Registry::remove(const string &eid) {
    return units_.erase(eid) > 0;
}

vector<Unit> Registry::ordered() const {
    vector<Unit> rows;
    for (const auto &entry : units_) {
        rows.push_back(entry.second);
    }
    return rows;
}

Counts Registry::counts() const {
    Counts result;
    result.total = static_cast<i64>(units_.size());
    for (const auto &entry : units_) {
        if (entry.second.status == "ACTIVE") {
            result.active += 1;
        }
    }
    result.kia = result.total - result.active;
    return result;
}

RegistrySnapshot Registry::snapshot() const {
    RegistrySnapshot snap;
    snap.capacity = capacity_;
    snap.rows = ordered();
    return snap;
}

void Registry::restore(const RegistrySnapshot &snap) {
    capacity_ = snap.capacity;
    units_.clear();
    for (const Unit &row : snap.rows) {
        units_[row.eid] = row;
    }
}

i64 Registry::capacity() const {
    return capacity_;
}

i64 Registry::count() const {
    return static_cast<i64>(units_.size());
}
}  // namespace engine
