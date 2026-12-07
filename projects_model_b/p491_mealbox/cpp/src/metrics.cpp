#include "common.hpp"

namespace engine {

MenuStats menu_stats(vector<i64> prices) {
    MenuStats stats;
    sort(prices.begin(), prices.end());
    stats.count = static_cast<i64>(prices.size());
    if (stats.count == 0) {
        return stats;
    }
    for (i64 price : prices) {
        stats.total += price;
    }
    stats.average = stats.total / stats.count;
    i64 middle = stats.count / 2;
    if (stats.count % 2 == 1) {
        stats.median = prices[static_cast<size_t>(middle)];
    } else {
        stats.median = (prices[static_cast<size_t>(middle - 1)] + prices[static_cast<size_t>(middle)]) / 2;
    }
    return stats;
}

string render_register(const Subscriber& user) {
    ostringstream out;
    out << "OK REGISTERED " << user.uid << " plan=" << user.plan
        << " capacity=" << plan_capacity(user.plan) << " budget=" << plan_budget(user.plan)
        << " zip=" << user.zipcode;
    return out.str();
}

string render_item(const Item& item) {
    ostringstream out;
    out << "OK ITEM " << item.item_id << " restaurant=" << item.restaurant
        << " price=" << item.price << " prep=" << item.prep << " slots=" << item.slots;
    return out.str();
}

string render_basket(const string& verb, const Subscriber& user, const string& item_id,
                     i64 qty, i64 meals, i64 subtotal) {
    ostringstream out;
    out << "OK " << verb << " " << user.uid << " item=" << item_id << " qty=" << qty
        << " meals=" << meals << "/" << plan_capacity(user.plan)
        << " subtotal=" << subtotal << "/" << plan_budget(user.plan);
    return out.str();
}

string render_schedule(const Subscriber& user, i64 fee, i64 subtotal) {
    ostringstream out;
    out << "OK SCHEDULE " << user.uid << " day=" << user.day << " window=" << user.window
        << " fee=" << fee << " total=" << subtotal + fee << " subtotal=" << subtotal;
    return out.str();
}

string render_rollback(const Subscriber& user, i64 meals, i64 subtotal) {
    ostringstream out;
    out << "OK ROLLBACK " << user.uid << " version=" << user.version << " meals=" << meals
        << " subtotal=" << subtotal << " day=" << user.day << " window=" << user.window;
    return out.str();
}

vector<string> render_leaderboard(const vector<pair<string, Score>>& rows, const MenuStats& stats) {
    vector<string> lines;
    for (size_t index = 0; index < rows.size(); ++index) {
        ostringstream out;
        out << "TOP " << index + 1 << "|" << rows[index].first
            << "|qty=" << rows[index].second.qty << "|revenue=" << rows[index].second.revenue;
        lines.push_back(out.str());
    }
    i64 total_qty = 0;
    i64 total_revenue = 0;
    for (const auto& row : rows) {
        total_qty += row.second.qty;
        total_revenue += row.second.revenue;
    }
    ostringstream summary;
    summary << "STATS items=" << stats.count << " qty=" << total_qty
            << " revenue=" << total_revenue << " avg_price=" << stats.average
            << " median_price=" << stats.median;
    lines.push_back(summary.str());
    return lines;
}

}  // namespace engine
