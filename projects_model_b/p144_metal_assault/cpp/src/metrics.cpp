#include "common.hpp"

namespace engine {
using namespace std;

i64 meanFloor(i64 total, i64 count) {
    return count == 0 ? 0 : total / count;
}

i64 medianLower(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

string summaryLine(const vector<Unit> &units) {
    i64 total = static_cast<i64>(units.size());
    i64 active = 0;
    i64 hpTotal = 0;
    i64 atkTotal = 0;
    vector<i64> hpValues;
    for (const Unit &unit : units) {
        if (unit.status == "ACTIVE") {
            active += 1;
        }
        hpTotal += unit.hp;
        atkTotal += unit.atk;
        hpValues.push_back(unit.hp);
    }
    return "SUMMARY count=" + to_string(total) + " active=" + to_string(active) +
        " kia=" + to_string(total - active) + " hp_total=" + to_string(hpTotal) +
        " atk_mean=" + to_string(meanFloor(atkTotal, total)) +
        " hp_median=" + to_string(medianLower(hpValues));
}

vector<string> reportLines(const vector<Unit> &units, i64 top) {
    vector<string> lines;
    lines.push_back(summaryLine(units));
    vector<Unit> leaders = topUnits(units, top);
    for (size_t index = 0; index < leaders.size(); ++index) {
        const Unit &unit = leaders[index];
        lines.push_back("RANK rank=" + to_string(static_cast<i64>(index + 1)) +
            " id=" + unit.eid + " score=" + to_string(scoreUnit(unit)) +
            " hp=" + to_string(unit.hp) + " atk=" + to_string(unit.atk) +
            " role=" + unit.role);
    }
    return lines;
}
}  // namespace engine
