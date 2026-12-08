#include "common.hpp"
using namespace std;
using namespace engine;

vector<Unit> engine::filter_units(const vector<Unit> &units, const string &side, const string &role) {
    vector<Unit> selected;
    for (const Unit &unit : units) {
        if (!side.empty() && unit.side != side) continue;
        if (!role.empty() && unit.role != role) continue;
        selected.push_back(unit.clone());
    }
    return selected;
}

i64 engine::sort_value(const Unit &unit, const string &field) {
    if (field == "hp") return unit.hp;
    if (field == "atk") return unit.atk;
    if (field == "def") return unit.defense;
    if (field == "spd") return unit.spd;
    return unit.energy;
}

vector<Unit> engine::rank_units(const vector<Unit> &units, const string &field, i64 top) {
    vector<Unit> ordered = units;
    sort(ordered.begin(), ordered.end(), [&field](const Unit &left, const Unit &right) {
        i64 delta = sort_value(right, field) - sort_value(left, field);
        if (delta != 0) return delta < 0;
        return left.uid < right.uid;
    });
    i64 keep = min<i64>(max<i64>(0, top), static_cast<i64>(ordered.size()));
    ordered.resize(static_cast<size_t>(keep));
    return ordered;
}
