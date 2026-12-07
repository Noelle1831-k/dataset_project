#include "app.hpp"

namespace app {

long long median_cost(const State &state) {
    std::vector<long long> values;
    for (const Sku &sku : state.skus) {
        if (sku.on_hand > 0) {
            values.push_back(sku.avg_cost);
        }
    }
    std::sort(values.begin(), values.end());
    std::size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

Totals totals(const State &state) {
    Totals agg = {0, 0, 0, 0};
    for (const Sku &sku : state.skus) {
        agg.revenue += sku.revenue;
        agg.sold += sku.sold;
        agg.demand += sku.demand;
        agg.stockouts += sku.stockouts;
    }
    return agg;
}

Ratios ratios(const State &state) {
    Totals agg = totals(state);
    Ratios view;
    view.onhand = total_onhand(state);
    long long demand = agg.demand > 0 ? agg.demand : 1;
    long long stock = view.onhand > 0 ? view.onhand : 1;
    view.stock_bps = agg.stockouts * 10000 / demand;
    view.turn_bps = agg.sold * 10000 / stock;
    return view;
}

std::string cmd_stats(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        return ERR_ARGS;
    }
    if (!state.ready) {
        return ERR_STATE;
    }
    Totals agg = totals(state);
    Ratios view = ratios(state);
    long long base = state.cogs > 0 ? state.cogs : 1;
    long long revenue_yield = agg.revenue * 10000 / base;
    long long holding_drag = state.holding * 10000 / base;
    long long score = revenue_yield - holding_drag;
    std::string report = "STATS skus=" + std::to_string(sku_count(state));
    report += " onhand=" + std::to_string(view.onhand);
    report += " cash=" + std::to_string(state.cash);
    report += " revenue=" + std::to_string(agg.revenue);
    report += " cogs=" + std::to_string(state.cogs);
    report += " holding=" + std::to_string(state.holding);
    report += " sold=" + std::to_string(agg.sold);
    report += " stockout_bps=" + std::to_string(view.stock_bps);
    report += " turnover_bps=" + std::to_string(view.turn_bps);
    report += " median_cost=" + std::to_string(median_cost(state));
    report += " score=" + std::to_string(score);
    return report;
}

}  // namespace app
