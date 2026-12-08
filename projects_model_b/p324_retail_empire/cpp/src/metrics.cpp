#include "common.hpp"

namespace engine {
using namespace std;

namespace {
i64 floor_div(i64 value, i64 divisor) {
    if (value >= 0) return value / divisor;
    return -((-value + divisor - 1) / divisor);
}
} // namespace

string met_store_line(const Store &store) {
    return "STORE " + store.sid + " REGION=" + store.region +
           " NET=" + to_string(dom_net_profit(store)) +
           " CASH=" + to_string(store.cash) +
           " REVENUE=" + to_string(store.revenue) +
           " UNITS=" + to_string(store.units) +
           " DAYS=" + to_string(store.days) +
           " STOCK=" + to_string(dom_stock_units(store));
}

string met_total_line(Registry &reg) {
    Totals agg = reg.totals();
    return "TOTAL COUNT=" + to_string(agg.count) + " NET=" + to_string(agg.net) +
           " REVENUE=" + to_string(agg.revenue) + " UNITS=" + to_string(agg.units) +
           " STOCK=" + to_string(agg.stock);
}

Stats met_calculate_stats(Registry &reg) {
    vector<i64> values;
    for (Store *store : reg.ordered()) values.push_back(dom_net_profit(*store));
    sort(values.begin(), values.end());
    Stats stats;
    stats.count = static_cast<i64>(values.size());
    if (values.empty()) return stats;
    i64 total = 0;
    for (i64 value : values) total += value;
    stats.mean = floor_div(total, stats.count);
    stats.median = values[static_cast<size_t>(stats.count / 2)];
    if (stats.count % 2 == 0) {
        size_t half = static_cast<size_t>(stats.count / 2);
        stats.median = floor_div(values[half - 1] + values[half], 2);
    }
    stats.p90 = values[static_cast<size_t>((stats.count - 1) * 9 / 10)];
    stats.top = values.back();
    for (i64 value : values) {
        if (stats.median > 0 && value > stats.median * 2) stats.outliers += 1;
    }
    return stats;
}

string met_stats_line(Registry &reg) {
    Stats stats = met_calculate_stats(reg);
    if (stats.count == 0) return "STATS COUNT=0";
    return "STATS COUNT=" + to_string(stats.count) +
           " MEAN_NET=" + to_string(stats.mean) +
           " MEDIAN_NET=" + to_string(stats.median) +
           " P90_NET=" + to_string(stats.p90) +
           " TOP_NET=" + to_string(stats.top) +
           " OUTLIERS=" + to_string(stats.outliers);
}
} // namespace engine
