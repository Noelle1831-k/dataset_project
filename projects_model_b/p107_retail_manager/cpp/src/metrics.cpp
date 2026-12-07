#include "common.hpp"

using namespace std;
using namespace engine;

Report engine::computeReport(const StoreState &state, const ProductRegistry &registry) {
    Report report;
    report.day = state.day;
    report.cash = state.cash;
    report.stock = registry.totalStock();
    report.revenue = state.revenue;
    report.profit = state.profit();
    report.sold = state.unitsSold;
    if (state.revenue > 0) report.margin = truncDiv(report.profit * 10000, state.revenue);
    vector<i64> prices;
    for (const Product &product : registry.products()) prices.push_back(product.price);
    sort(prices.begin(), prices.end());
    if (!prices.empty()) {
        size_t middle = prices.size() / 2;
        report.median = prices.size() % 2 == 1 ? prices[middle]
            : (prices[middle - 1] + prices[middle]) / 2;
    }
    i64 bestUnits = 0;
    for (const auto &entry : state.soldBySku) {
        if (entry.second > bestUnits || (entry.second == bestUnits && entry.second > 0 && entry.first < report.top)) {
            report.top = entry.first;
            bestUnits = entry.second;
        }
    }
    return report;
}

string engine::renderReport(const StoreState &state, const ProductRegistry &registry) {
    Report report = computeReport(state, registry);
    return "REPORT day=" + to_string(report.day) + " cash=" + to_string(report.cash)
        + " stock=" + to_string(report.stock) + " revenue=" + to_string(report.revenue)
        + " profit=" + to_string(report.profit) + " margin_bps=" + to_string(report.margin)
        + " sold=" + to_string(report.sold) + " median_price=" + to_string(report.median)
        + " top_sku=" + report.top;
}

vector<string> engine::renderFilter(const SearchResult &result) {
    vector<string> lines;
    lines.push_back("FILTER count=" + to_string(result.count));
    for (const SearchRow &row : result.rows) {
        lines.push_back("ITEM sku=" + row.sku + " price=" + to_string(row.price)
            + " stock=" + to_string(row.stock) + " sold=" + to_string(row.sold));
    }
    return lines;
}
