#include "common.hpp"

using namespace std;
using namespace engine;

Kpis engine::calculate_kpis(const StoreState& state) {
    Kpis kpis;
    i64 total_price = 0;
    i64 total_stock = 0;
    i64 count = 0;
    vector<i64> prices;
    for (const auto& entry : state.products) {
        const Product& item = entry.second;
        total_price += item.price;
        total_stock += item.stock;
        kpis.revenue += item.revenue;
        kpis.margin += item.margin;
        kpis.sold += item.sold;
        prices.push_back(item.price);
        count += 1;
    }
    if (count > 0) {
        kpis.avg_price = total_price / count;
        kpis.avg_stock = total_stock / count;
        sort(prices.begin(), prices.end());
        kpis.median_price = prices[(prices.size() - 1) / 2];
    }
    if (kpis.revenue > 0) {
        kpis.margin_bps = trunc_div(kpis.margin * 10000, kpis.revenue);
    }
    return kpis;
}

vector<string> engine::render_filter(i64 matched,
                                     const vector<const Product*>& rows) {
    vector<string> lines;
    lines.push_back("FILTER matched=" + to_string(matched) +
                    " shown=" + to_string(rows.size()));
    for (const Product* item : rows) {
        lines.push_back("PRODUCT sku=" + item->sku +
                        " price=" + to_string(item->price) +
                        " stock=" + to_string(item->stock) +
                        " sold=" + to_string(item->sold) +
                        " margin=" + to_string(item->margin));
    }
    return lines;
}

vector<string> engine::render_report(const Summary& summary, const Kpis& kpis,
                                     const vector<const Product*>& top) {
    vector<string> lines;
    lines.push_back(
        "REPORT tick=" + to_string(summary.tick) +
        " products=" + to_string(summary.products) +
        " capital=" + to_string(summary.capital) +
        " inventory=" + to_string(summary.inventory) +
        " equity=" + to_string(summary.equity) +
        " revenue=" + to_string(kpis.revenue) +
        " margin=" + to_string(kpis.margin) +
        " sold=" + to_string(kpis.sold) +
        " reputation=" + to_string(summary.reputation) +
        " history=" + to_string(summary.history));
    lines.push_back(
        "KPI avg_price=" + to_string(kpis.avg_price) +
        " median_price=" + to_string(kpis.median_price) +
        " avg_stock=" + to_string(kpis.avg_stock) +
        " margin_bps=" + to_string(kpis.margin_bps));
    i64 rank = 1;
    for (const Product* item : top) {
        lines.push_back("TOP rank=" + to_string(rank) +
                        " sku=" + item->sku +
                        " margin=" + to_string(item->margin) +
                        " revenue=" + to_string(item->revenue));
        rank += 1;
    }
    return lines;
}
