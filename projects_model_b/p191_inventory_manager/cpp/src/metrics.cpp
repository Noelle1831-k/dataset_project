#include "common.hpp"

namespace engine {
using namespace std;

i64 serviceScore(const Item &item) {
    if (item.received <= 0) {
        return 0;
    }
    return item.sold * 10000 / item.received;
}

i64 medianLower(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    return ordered[(ordered.size() - 1) / 2];
}

i64 percentile(const vector<i64> &values, int pct) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t index = (ordered.size() - 1) * static_cast<size_t>(pct) / 100;
    return ordered[index];
}

Summary evaluate(const Registry &registry, const State &state) {
    Summary summary;
    vector<Item> items = registry.sortedItems();
    vector<i64> stocks;
    for (const Item &item : items) {
        stocks.push_back(item.stock);
        summary.units += item.stock;
        summary.value += item.value();
    }
    summary.skus = static_cast<i64>(items.size());
    summary.cash = state.cash;
    summary.revenue = state.revenue;
    summary.cogs = state.cogs;
    summary.profit = state.revenue - state.cogs;
    summary.demand = state.demand;
    summary.filled = state.filled;
    summary.stockouts = state.stockouts;
    summary.fillBps = state.demand > 0 ? state.filled * 10000 / state.demand : 0;
    summary.turnoverBps = summary.value > 0 ? state.cogs * 10000 / summary.value : 0;
    summary.avgStock = items.empty() ? 0 : summary.units / static_cast<i64>(items.size());
    summary.medianStock = medianLower(stocks);
    summary.p90Stock = percentile(stocks, 90);
    summary.low = registry.lowCount();
    summary.out = registry.outCount();
    return summary;
}

string reportLine(const Summary &summary) {
    ostringstream out;
    out << "REPORT skus=" << summary.skus
        << " units=" << summary.units
        << " value=" << summary.value
        << " cash=" << summary.cash
        << " revenue=" << summary.revenue
        << " cogs=" << summary.cogs
        << " profit=" << summary.profit
        << " demand=" << summary.demand
        << " filled=" << summary.filled
        << " stockouts=" << summary.stockouts
        << " fill_bps=" << summary.fillBps
        << " turnover_bps=" << summary.turnoverBps
        << " avg_stock=" << summary.avgStock
        << " median_stock=" << summary.medianStock
        << " p90_stock=" << summary.p90Stock
        << " low=" << summary.low
        << " out=" << summary.out;
    return out.str();
}

}  // namespace engine
