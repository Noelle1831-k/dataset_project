// Integer statistical rollups, median/percentile selection, and formatting.
#include "common.hpp"

namespace engine {
using namespace std;

static i64 met_median(const vector<i64> &values) {
    size_t n = values.size();
    if (n == 0) {
        return 0;
    }
    if (n % 2 == 1) {
        return values[n / 2];
    }
    return (values[n / 2 - 1] + values[n / 2]) / 2;
}

static i64 met_percentile(const vector<i64> &values, i64 percent) {
    if (values.empty()) {
        return 0;
    }
    size_t index = static_cast<size_t>((static_cast<i64>(values.size()) - 1) * percent / 100);
    return values[index];
}

Metrics met_calculate(const World &world, const Registry &registry) {
    vector<i64> values;
    for (const Unit *unit : registry.all()) {
        values.push_back(unit->power);
    }
    sort(values.begin(), values.end());
    Metrics data;
    data.units = static_cast<i64>(values.size());
    data.power_total = registry.total_power();
    data.power_mean = data.units > 0 ? data.power_total / data.units : 0;
    data.power_median = met_median(values);
    data.power_p90 = met_percentile(values, 90);
    data.power_max = values.empty() ? 0 : values.back();
    data.upkeep_total = registry.total_upkeep();
    data.supply_left = world.supply - registry.total_upkeep();
    data.tick = world.tick;
    map<string, i64> counts = registry.status_counts();
    data.garrison = counts[GARRISON];
    data.marching = counts[MARCHING];
    data.fortified = counts[FORTIFIED];
    data.engaged = counts[ENGAGED];
    return data;
}

string met_render(const World &world, const Registry &registry) {
    Metrics data = met_calculate(world, registry);
    return "OK REPORT units=" + to_string(data.units) +
           " power_total=" + to_string(data.power_total) +
           " power_mean=" + to_string(data.power_mean) +
           " power_median=" + to_string(data.power_median) +
           " power_p90=" + to_string(data.power_p90) +
           " power_max=" + to_string(data.power_max) +
           " upkeep_total=" + to_string(data.upkeep_total) +
           " supply_left=" + to_string(data.supply_left) +
           " tick=" + to_string(data.tick) +
           " garrison=" + to_string(data.garrison) +
           " marching=" + to_string(data.marching) +
           " fortified=" + to_string(data.fortified) +
           " engaged=" + to_string(data.engaged);
}
}  // namespace engine
