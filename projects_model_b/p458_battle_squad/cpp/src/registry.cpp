#include "common.hpp"

using namespace std;
using namespace engine;

size_t engine::Registry::index_of(const string& id) const {
    for (size_t pos = 0; pos < units.size(); ++pos) {
        if (units[pos].id == id) {
            return pos;
        }
    }
    return units.size();
}

const Unit* engine::Registry::find(const string& id) const {
    size_t pos = index_of(id);
    return pos == units.size() ? nullptr : &units[pos];
}

Unit* engine::Registry::find_mut(const string& id) {
    size_t pos = index_of(id);
    return pos == units.size() ? nullptr : &units[pos];
}

bool engine::Registry::add(const Unit& unit) {
    if (units.size() >= MAX_UNITS || find(unit.id) != nullptr) {
        return false;
    }
    units.push_back(unit);
    return true;
}

bool engine::Registry::remove(const string& id, Unit& removed) {
    size_t pos = index_of(id);
    if (pos == units.size()) {
        return false;
    }
    removed = units[pos];
    units.erase(units.begin() + static_cast<long>(pos));
    return true;
}

Unit* engine::Registry::update(const string& id, optional<i64> power,
                               optional<i64> stamina, optional<i64> cost) {
    Unit* unit = find_mut(id);
    if (unit == nullptr) {
        return nullptr;
    }
    *unit = dom_with_stats(*unit, power, stamina, cost);
    return unit;
}

size_t engine::Registry::count() const { return units.size(); }

size_t engine::reg_size(const Registry& registry) {
    return registry.count();
}

size_t engine::Registry::active_count() const {
    size_t total = 0;
    for (const Unit& unit : units) {
        if (unit.active == 1) {
            ++total;
        }
    }
    return total;
}

i64 engine::Registry::total_power() const {
    i64 total = 0;
    for (const Unit& unit : units) {
        total += unit.power;
    }
    return total;
}
