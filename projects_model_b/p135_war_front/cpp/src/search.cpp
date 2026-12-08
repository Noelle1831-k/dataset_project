#include "common.hpp"

using namespace std;

namespace engine {

Criteria build_criteria(const vector<string>& tokens) {
    map<string, string> pairs = decode_pairs(tokens);
    Criteria criteria;
    for (const auto& entry : pairs) {
        const string& key = entry.first;
        const string& value = entry.second;
        if (key == "kind") {
            criteria.has_kind = true;
            criteria.kind = decode_kind(value);
        } else if (key == "front") {
            criteria.has_front = true;
            criteria.front = decode_front(value);
        } else if (key == "status") {
            if (!valid_status(value)) {
                fail("BAD_FILTER");
            }
            criteria.has_status = true;
            criteria.status = value;
        } else if (key == "id") {
            criteria.has_id = true;
            criteria.id = decode_id(value);
        } else if (key == "min_power") {
            criteria.has_min = true;
            criteria.min_power = decode_uint(value, 0, 20000);
        } else if (key == "max_power") {
            criteria.has_max = true;
            criteria.max_power = decode_uint(value, 0, 20000);
        } else {
            fail("BAD_FILTER");
        }
    }
    if (criteria.has_min && criteria.has_max &&
        criteria.min_power > criteria.max_power) {
        fail("BAD_FILTER");
    }
    return criteria;
}

bool matches(const Unit& unit, const Criteria& criteria) {
    if (criteria.has_id && unit.uid != criteria.id) {
        return false;
    }
    if (criteria.has_kind && unit.kind != criteria.kind) {
        return false;
    }
    if (criteria.has_status && unit.status != criteria.status) {
        return false;
    }
    if (criteria.has_front && unit.front != criteria.front) {
        return false;
    }
    i64 power = unit.power();
    if (criteria.has_min && power < criteria.min_power) {
        return false;
    }
    if (criteria.has_max && power > criteria.max_power) {
        return false;
    }
    return true;
}

namespace {

bool stronger(const Unit& left, const Unit& right) {
    i64 lp = left.power();
    i64 rp = right.power();
    if (lp != rp) {
        return lp > rp;
    }
    return left.uid < right.uid;
}

}  // namespace

vector<Unit> filter_units(const Registry& registry, const Criteria& criteria) {
    vector<Unit> selected;
    for (const Unit& unit : registry.ordered()) {
        if (matches(unit, criteria)) {
            selected.push_back(unit);
        }
    }
    sort(selected.begin(), selected.end(), stronger);
    return selected;
}

vector<Unit> top_units(const Registry& registry, i64 count) {
    vector<Unit> candidates;
    for (const Unit& unit : registry.ordered()) {
        if (unit.status != kDestroyed) {
            candidates.push_back(unit);
        }
    }
    sort(candidates.begin(), candidates.end(), stronger);
    if (count >= 0 && static_cast<size_t>(count) < candidates.size()) {
        candidates.resize(static_cast<size_t>(count));
    }
    return candidates;
}

}  // namespace engine
