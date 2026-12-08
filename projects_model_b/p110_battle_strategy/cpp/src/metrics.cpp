#include "common.hpp"

namespace engine {

using namespace std;

i64 meanValue(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (const i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 lowerMedian(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    return ordered[(ordered.size() - 1) / 2];
}

int readyCount(const vector<Unit> &units) {
    int total = 0;
    for (const Unit &unit : units) {
        if (unit.morale >= 20 && unit.strength >= 25) {
            total++;
        }
    }
    return total;
}

vector<string> boardDigest(const Registry &registry) {
    vector<string> lines;
    const vector<Unit> active = registry.activeUnits();
    lines.push_back("REPORT tick=" + to_string(registry.tick) + " zones=" + to_string(registry.zones)
                    + " active=" + to_string(active.size()));
    for (const string &side : {string("BLUE"), string("RED")}) {
        int count = 0;
        i64 strength = 0;
        i64 morale = 0;
        for (const Unit &unit : active) {
            if (unit.side == side) {
                count++;
                strength += unit.strength;
                morale += unit.morale;
            }
        }
        lines.push_back("FORCE side=" + side + " units=" + to_string(count) + " str="
                        + to_string(strength) + " morale=" + to_string(morale));
    }
    vector<i64> strengths;
    vector<i64> morales;
    for (const Unit &unit : active) {
        strengths.push_back(unit.strength);
        morales.push_back(unit.morale);
    }
    lines.push_back("STATS n=" + to_string(active.size()) + " str_mean=" + to_string(meanValue(strengths))
                    + " str_median=" + to_string(lowerMedian(strengths)) + " morale_mean="
                    + to_string(meanValue(morales)) + " ready=" + to_string(readyCount(active)));
    const string blueSide = "BLUE";
    const string redSide = "RED";
    const i64 blue = registry.totalStr(&blueSide);
    const i64 red = registry.totalStr(&redSide);
    if (blue == 0 && red == 0) {
        lines.push_back("LEADER side=NONE str=0");
    } else if (blue >= red) {
        lines.push_back("LEADER side=BLUE str=" + to_string(blue));
    } else {
        lines.push_back("LEADER side=RED str=" + to_string(red));
    }
    return lines;
}

vector<string> renderUnits(const vector<Unit> &units) {
    vector<Unit> ordered = units;
    sortUnits(ordered);
    vector<string> lines;
    for (const Unit &unit : ordered) {
        lines.push_back(renderUnit(unit));
    }
    lines.push_back("COUNT n=" + to_string(units.size()));
    return lines;
}

}  // namespace engine
