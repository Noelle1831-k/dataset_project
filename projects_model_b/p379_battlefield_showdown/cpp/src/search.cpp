#include "common.hpp"

namespace engine {

namespace {
const vector<string> kSortKeys{"ID", "HP", "DAMAGE", "KILLS", "ARMOR",
                               "SCORE"};

i64 value_for(const Unit &unit, const string &key) {
    if (key == "HP") {
        return unit.hp;
    }
    if (key == "DAMAGE") {
        return unit.damage;
    }
    if (key == "KILLS") {
        return unit.kills;
    }
    if (key == "ARMOR") {
        return unit.armor;
    }
    if (key == "SCORE") {
        return unit_score(unit);
    }
    return 0;
}
}  // namespace

bool search_is_sort_key(const string &key) {
    return std::find(kSortKeys.begin(), kSortKeys.end(), key)
        != kSortKeys.end();
}

bool UnitFilter::matches(const Unit &unit) const {
    if (use_team && unit.team != team) {
        return false;
    }
    if (use_status && unit.status != status) {
        return false;
    }
    if (use_weapon && unit.weapon != weapon) {
        return false;
    }
    if (use_min_hp && unit.hp < min_hp) {
        return false;
    }
    return true;
}

vector<Unit> search_filter(const vector<Unit> &units,
                           const UnitFilter &filter) {
    vector<Unit> kept;
    for (const Unit &unit : units) {
        if (filter.matches(unit)) {
            kept.push_back(unit);
        }
    }
    return kept;
}

vector<Unit> search_sort(vector<Unit> units, const string &key,
                         bool descending) {
    std::sort(units.begin(), units.end(),
              [&key, descending](const Unit &left, const Unit &right) {
                  if (key == "ID") {
                      return descending ? left.callsign > right.callsign
                                        : left.callsign < right.callsign;
                  }
                  i64 left_value = value_for(left, key);
                  i64 right_value = value_for(right, key);
                  if (left_value != right_value) {
                      return descending ? left_value > right_value
                                        : left_value < right_value;
                  }
                  return left.callsign < right.callsign;
              });
    return units;
}

vector<Unit> search_rank(const vector<Unit> &units, const string &metric,
                         i64 limit) {
    string key = search_is_sort_key(metric) ? metric : "DAMAGE";
    vector<Unit> ordered = units;
    std::sort(ordered.begin(), ordered.end(),
              [&key](const Unit &left, const Unit &right) {
                  i64 left_value = value_for(left, key);
                  i64 right_value = value_for(right, key);
                  if (left_value != right_value) {
                      return left_value > right_value;
                  }
                  return left.callsign < right.callsign;
              });
    if (limit >= 0 && static_cast<size_t>(limit) < ordered.size()) {
        ordered.resize(static_cast<size_t>(limit));
    }
    return ordered;
}

i64 search_metric_value(const Unit &unit, const string &metric) {
    return value_for(unit, search_is_sort_key(metric) ? metric : "DAMAGE");
}

}  // namespace engine
