#include "app.hpp"

AggregateStats aggregate(const Store &store, const std::string &category) {
    std::vector<Product> items = order_products(store, category);
    AggregateStats stats;
    stats.count = items.size();
    stats.revenue = 0;
    stats.cost = 0;
    for (const Product &item : items) {
        stats.revenue += item.revenue;
        stats.cost += item.cost;
    }
    stats.profit = stats.revenue - stats.cost;
    stats.margin = margin_bp(stats.revenue, stats.cost);
    long long count = static_cast<long long>(items.size());
    stats.avg_revenue = trunc_div(stats.revenue, count);
    stats.avg_cost = trunc_div(stats.cost, count);
    stats.avg_profit = trunc_div(stats.profit, count);
    stats.best = items.empty() ? "-" : items.front().pid;
    stats.worst = items.empty() ? "-" : items.back().pid;
    return stats;
}

std::vector<std::string> report_lines(const Store &store, const std::string &category) {
    AggregateStats stats = aggregate(store, category);
    std::vector<std::string> lines;
    lines.push_back("OK REPORT " + std::to_string(stats.count) + " " +
                    std::to_string(stats.revenue) + " " + std::to_string(stats.cost) + " " +
                    std::to_string(stats.profit) + " " + std::to_string(stats.margin));
    lines.push_back("STATS avg_revenue=" + std::to_string(stats.avg_revenue) +
                    " avg_cost=" + std::to_string(stats.avg_cost) +
                    " avg_profit=" + std::to_string(stats.avg_profit) +
                    " best=" + stats.best + " worst=" + stats.worst);
    return lines;
}
