#include "common.hpp"
namespace engine {
using namespace std;
static i64 median_of(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}
static i64 percentile_of(vector<i64> values, i64 percent) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    i64 rank = (percent * static_cast<i64>(values.size()) + 99) / 100;
    return values[static_cast<size_t>(max<i64>(0, rank - 1))];
}
static vector<string> leaderboard(const Registry &registry, const vector<Order> &active, i64 top) {
    map<string, pair<i64, i64>> rows;
    for (const Order &order : active) {
        const Dish &dish = registry.dishes.at(order.did);
        auto &row = rows[dish.rest];
        row.first += dish.price * order.qty;
        row.second += 1;
    }
    vector<pair<string, pair<i64, i64>>> ranked(rows.begin(), rows.end());
    sort(ranked.begin(), ranked.end(), [](const auto &left, const auto &right) {
        if (left.second.first != right.second.first) return left.second.first > right.second.first;
        if (left.second.second != right.second.second) return left.second.second > right.second.second;
        return left.first < right.first;
    });
    vector<string> lines;
    for (size_t index = 0; index < ranked.size() && static_cast<i64>(index) < top; ++index) {
        lines.push_back("RANK rank=" + to_string(index + 1) + " rest=" + ranked[index].first +
                        " orders=" + to_string(ranked[index].second.second) +
                        " revenue=" + to_string(ranked[index].second.first));
    }
    return lines;
}
vector<string> build_report(const Registry &registry, i64 top) {
    vector<Order> active = registry.active_orders();
    vector<i64> tickets;
    i64 revenue = 0;
    for (const Order &order : active) {
        const Dish &dish = registry.dishes.at(order.did);
        i64 value = dish.price * order.qty + (order.mode == "delivery" ? 299 : 0);
        tickets.push_back(value);
        revenue += value;
    }
    i64 mean = active.empty() ? 0 : revenue / static_cast<i64>(active.size());
    i64 outliers = 0;
    for (i64 value : tickets) if (value > mean * 2) ++outliers;
    Counts counts = registry.counts();
    vector<string> lines = {"REPORT dishes=" + to_string(counts.dishes) + " orders=" + to_string(counts.orders) +
        " active=" + to_string(counts.active) + " cancelled=" + to_string(counts.cancelled) +
        " revenue=" + to_string(revenue) + " avg_ticket=" + to_string(mean) +
        " median_ticket=" + to_string(median_of(tickets)) + " p90_ticket=" +
        to_string(percentile_of(tickets, 90)) + " outliers=" + to_string(outliers)};
    vector<string> ranks = leaderboard(registry, active, top);
    lines.insert(lines.end(), ranks.begin(), ranks.end());
    return lines;
}
string render_dish(const Dish &dish) {
    string tags = dish.tags.empty() ? "-" : dish.tags[0];
    for (size_t index = 1; index < dish.tags.size(); ++index) tags += "," + dish.tags[index];
    return "DISH id=" + dish.did + " rest=" + dish.rest + " price=" + to_string(dish.price) +
           " prep=" + to_string(dish.prep) + " tags=" + tags;
}
string render_order(const Order &order, const Dish &dish, i64 total) {
    return "ORDER id=" + order.oid + " dish=" + order.did + " rest=" + dish.rest +
           " qty=" + to_string(order.qty) + " mode=" + order.mode + " slot=" + to_string(order.slot) +
           " total=" + to_string(total) + " status=" + status_text(order.status);
}
}
