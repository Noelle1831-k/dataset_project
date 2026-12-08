#include "common.hpp"

using namespace std;

namespace engine {

Stats compute_stats(const Registry& registry) {
    vector<Unit> live = registry.live_units();
    Stats stats;
    vector<i64> powers;
    set<string> fronts;
    for (const Unit& unit : live) {
        if (unit.status == kDeployed) {
            stats.deployed += 1;
        } else if (unit.status == kReserve) {
            stats.reserve += 1;
        }
        if (unit.front != kNoFront) {
            fronts.insert(unit.front);
        }
        powers.push_back(unit.power());
    }
    sort(powers.begin(), powers.end());
    i64 count = static_cast<i64>(powers.size());
    stats.units = count;
    stats.destroyed = registry.destroyed;
    stats.fronts = static_cast<i64>(fronts.size());
    for (i64 power : powers) {
        stats.total_power += power;
    }
    if (count > 0) {
        stats.mean_power = stats.total_power / count;
        if (count % 2 == 1) {
            stats.median_power = powers[static_cast<size_t>(count / 2)];
        } else {
            i64 left = powers[static_cast<size_t>(count / 2 - 1)];
            i64 right = powers[static_cast<size_t>(count / 2)];
            stats.median_power = (left + right) / 2;
        }
        stats.max_power = powers.back();
    }
    return stats;
}

string render_stats(const Stats& stats) {
    return "STATS units=" + to_string(stats.units) +
           " deployed=" + to_string(stats.deployed) +
           " reserve=" + to_string(stats.reserve) +
           " destroyed=" + to_string(stats.destroyed) +
           " fronts=" + to_string(stats.fronts) +
           " total_power=" + to_string(stats.total_power) +
           " mean_power=" + to_string(stats.mean_power) +
           " median_power=" + to_string(stats.median_power) +
           " max_power=" + to_string(stats.max_power);
}

string render_unit(const Unit& unit) {
    return "UNIT " + unit.uid + " " + unit.kind + " " +
           to_string(unit.strength) + " " + to_string(unit.supply) + " " +
           unit.front + " " + unit.status + " " + to_string(unit.power());
}

string render_rank(i64 index, const Unit& unit) {
    return "RANK " + to_string(index) + " " + unit.uid + " " +
           to_string(unit.power());
}

}  // namespace engine
