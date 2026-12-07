#include "app.hpp"

int median_prices(std::vector<int> prices) {
    int n = static_cast<int>(prices.size());
    if (n == 0) {
        return 0;
    }
    if (n % 2 == 1) {
        return prices[n / 2];
    }
    int lo = prices[n / 2 - 1];
    int hi = prices[n / 2];
    return (lo + hi) / 2;
}

int mean_prices(const std::vector<int> &prices) {
    if (prices.empty()) {
        return 0;
    }
    int total = 0;
    for (std::size_t i = 0; i < prices.size(); i += 1) {
        total += prices[i];
    }
    return total / static_cast<int>(prices.size());
}

std::string build_stats(const State &state, int undo_depth) {
    std::vector<int> prices = price_list(state);
    int net = state.revenue - state.cost;
    BestDish best = best_by_net(state);
    std::string top_name = best.found ? best.name : "-";
    int top_net = best.found ? best.net : 0;
    std::vector<std::string> lines;
    lines.push_back("CASH " + std::to_string(state.cash));
    lines.push_back("TICK " + std::to_string(state.tick));
    lines.push_back("STOCK " + std::to_string(state.stock));
    lines.push_back("DISHES " + std::to_string(menu_size(state)));
    lines.push_back("STAFF " + std::to_string(state.staff.size()));
    lines.push_back("ACTIVE " + std::to_string(count_active_staff(state)));
    lines.push_back("REVENUE " + std::to_string(state.revenue));
    lines.push_back("PROFIT " + std::to_string(net));
    lines.push_back("PLATES " + std::to_string(state.plates));
    lines.push_back("UNITCOST " + std::to_string(UNIT_COST));
    lines.push_back("UNDO " + std::to_string(undo_depth));
    lines.push_back("AVGPRICE " + std::to_string(mean_prices(prices)));
    lines.push_back("MEDIAN " + std::to_string(median_prices(prices)));
    lines.push_back("TOP " + top_name + " " + std::to_string(top_net));
    std::string report;
    for (std::size_t i = 0; i < lines.size(); i += 1) {
        if (i > 0) {
            report += "\n";
        }
        report += lines[i];
    }
    return report;
}
