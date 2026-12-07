#include "common.hpp"

#include <algorithm>
#include <cmath>

using namespace std;
using namespace engine;

i64 engine::meanLevelX100(const vector<Building> &buildings) {
    i64 total = 0;
    for (const Building &building : buildings) total += building.level * 100;
    if (buildings.empty()) return 0;
    return total / static_cast<i64>(buildings.size());
}

i64 engine::medianLevelX100(const vector<Building> &buildings) {
    vector<int> levels;
    for (const Building &building : buildings) levels.push_back(building.level);
    if (levels.empty()) return 0;
    sort(levels.begin(), levels.end());
    size_t middle = levels.size() / 2;
    if (levels.size() % 2 == 1) return levels[middle] * 100;
    return (levels[middle - 1] + levels[middle]) * 50;
}

i64 engine::levelSpread(const vector<Building> &buildings) {
    if (buildings.empty()) return 0;
    int low = buildings.front().level;
    int high = low;
    for (const Building &building : buildings) {
        low = min(low, building.level);
        high = max(high, building.level);
    }
    return high - low;
}

i64 engine::utilizationX100(i64 population, i64 capacity) {
    if (capacity <= 0) return 0;
    i64 ratio = population * 100 / capacity;
    return min<i64>(100, max<i64>(0, ratio));
}

i64 engine::districtScore(const DistrictRow &row) {
    return row.tax * 4 + row.capacity + row.jobs * 2 - row.upkeep * 3;
}

vector<string> engine::renderSummary(const Registry &registry) {
    const CityState &state = registry.raw();
    Totals totals = registry.totals();
    vector<Building> lots = registry.ordered();
    KindCounts counts = registry.kindCounts();
    string city = "CITY tick=" + to_string(state.tick) +
                  " treasury=" + to_string(state.treasury) +
                  " population=" + to_string(state.population) +
                  " happiness=" + to_string(state.happiness) +
                  " buildings=" + to_string(lots.size()) +
                  " capacity=" + to_string(totals.capacity) +
                  " jobs=" + to_string(totals.jobs) +
                  " revenue=" + to_string(totals.tax) +
                  " upkeep=" + to_string(totals.upkeep);
    string stats = "METRICS mean_level_x100=" + to_string(meanLevelX100(lots)) +
                   " median_level_x100=" + to_string(medianLevelX100(lots)) +
                   " utilization_x100=" +
                   to_string(utilizationX100(state.population, totals.capacity)) +
                   " level_spread=" + to_string(levelSpread(lots));
    string kinds = "KINDS res=" + to_string(counts.counts[0]) +
                   " com=" + to_string(counts.counts[1]) +
                   " ind=" + to_string(counts.counts[2]);
    return {city, stats, kinds};
}

string engine::renderRow(const Building &building) {
    return "ROW id=" + building.ident + " kind=" + kindName(building.kind) +
           " district=" + building.district +
           " level=" + to_string(building.level) +
           " capacity=" + to_string(buildingCapacity(building)) +
           " jobs=" + to_string(buildingJobs(building)) +
           " tax=" + to_string(buildingTax(building)) +
           " upkeep=" + to_string(buildingUpkeep(building));
}

string engine::renderRank(int position, const DistrictRow &row) {
    return "RANK pos=" + to_string(position) + " district=" + row.district +
           " buildings=" + to_string(row.buildings) +
           " capacity=" + to_string(row.capacity) +
           " jobs=" + to_string(row.jobs) + " tax=" + to_string(row.tax) +
           " upkeep=" + to_string(row.upkeep) + " score=" + to_string(row.score);
}
