#include "common.hpp"
using namespace std;
using namespace engine;

Aggregate engine::aggregate(const vector<Unit> &units) {
    Aggregate result;
    result.units = static_cast<i64>(units.size());
    if (units.empty()) return result;
    vector<i64> hp_values;
    for (const Unit &unit : units) hp_values.push_back(unit.hp);
    sort(hp_values.begin(), hp_values.end());
    for (i64 value : hp_values) result.hp_total += value;
    size_t count = hp_values.size();
    result.hp_mean = result.hp_total / static_cast<i64>(count);
    if (count % 2 == 0) result.hp_median = (hp_values[count / 2 - 1] + hp_values[count / 2]) / 2;
    else result.hp_median = hp_values[count / 2];
    result.hp_p90 = hp_values[(count - 1) * 9 / 10];
    i64 energy = 0;
    for (const Unit &unit : units) energy += unit.energy;
    result.energy_mean = energy / static_cast<i64>(count);
    return result;
}

vector<string> engine::render_report(const vector<Unit> &units, const string &field, i64 top) {
    Aggregate stats = aggregate(units);
    vector<string> lines;
    lines.push_back("REPORT units=" + to_string(stats.units) + " hp_total=" + to_string(stats.hp_total) +
                    " hp_mean=" + to_string(stats.hp_mean) + " hp_median=" + to_string(stats.hp_median) +
                    " hp_p90=" + to_string(stats.hp_p90) + " energy_mean=" + to_string(stats.energy_mean));
    vector<Unit> ordered = rank_units(units, field, min<i64>(top, static_cast<i64>(units.size()) == 0 ? 1 : static_cast<i64>(units.size())));
    for (size_t index = 0; index < ordered.size(); ++index) {
        const Unit &unit = ordered[index];
        lines.push_back("RANK n=" + to_string(index + 1) + " id=" + unit.uid + " side=" + unit.side +
                        " role=" + unit.role + " sort=" + field + " value=" + to_string(sort_value(unit, field)) +
                        " hp=" + to_string(unit.hp) + " energy=" + to_string(unit.energy));
    }
    return lines;
}
