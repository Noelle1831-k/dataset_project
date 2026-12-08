#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::Registry::contains(const string &id) const {
    return units_.find(id) != units_.end();
}

const CoverageUnit &engine::Registry::get(const string &id) const {
    const auto found = units_.find(id);
    if (found == units_.end()) {
        throw ProtocolError("NOT_FOUND");
    }
    return found->second;
}

void engine::Registry::add(const CoverageUnit &unit) {
    if (contains(unit.id)) {
        throw ProtocolError("DUP_ID");
    }
    units_.emplace(unit.id, unit);
}

void engine::Registry::replace(const CoverageUnit &unit) {
    const auto found = units_.find(unit.id);
    if (found == units_.end()) {
        throw ProtocolError("NOT_FOUND");
    }
    found->second = unit;
}

void engine::Registry::remove(const string &id) {
    if (units_.erase(id) == 0) {
        throw ProtocolError("NOT_FOUND");
    }
}

vector<CoverageUnit> engine::Registry::list() const {
    vector<CoverageUnit> result;
    result.reserve(units_.size());
    for (const auto &entry : units_) {
        result.push_back(entry.second);
    }
    sort(result.begin(), result.end(), [](const CoverageUnit &left, const CoverageUnit &right) {
        return left.id < right.id;
    });
    return result;
}

size_t engine::Registry::size() const {
    return units_.size();
}

pair<i64, i64> engine::Registry::totals() const {
    i64 total = 0;
    i64 covered = 0;
    for (const auto &entry : units_) {
        total += entry.second.total;
        covered += entry.second.covered;
    }
    return {total, covered};
}

unordered_map<string, CoverageUnit> engine::Registry::snapshot() const {
    return units_;
}

void engine::Registry::restore(const unordered_map<string, CoverageUnit> &state) {
    units_ = state;
}

namespace {
std::vector<CoverageUnit> registry_copy_entries(const Registry &registry) {
    std::vector<CoverageUnit> copied;
    const std::vector<CoverageUnit> listed = registry.list();
    copied.reserve(listed.size());
    for (const CoverageUnit &unit : listed) {
        copied.push_back(unit);
    }
    return copied;
}
}

bool engine::registry_has(const Registry &registry, const string &id) {
    return registry.contains(id);
}

const CoverageUnit &engine::registry_lookup(const Registry &registry, const string &id) {
    return registry.get(id);
}

bool engine::registry_insert(Registry &registry, const CoverageUnit &unit) {
    registry.add(unit);
    return true;
}

bool engine::registry_update(Registry &registry, const CoverageUnit &unit) {
    registry.replace(unit);
    return true;
}

bool engine::registry_erase(Registry &registry, const string &id) {
    registry.remove(id);
    return true;
}

vector<CoverageUnit> engine::registry_entries(const Registry &registry) {
    return registry_copy_entries(registry);
}
