#include "common.hpp"

namespace engine {

vector<pair<string, Score>> rank_restaurants(const Registry& registry) {
    map<string, Score> scores;
    for (const auto& user_entry : registry.users) {
        for (const auto& selected : user_entry.second.selections) {
            auto item = registry.menu.find(selected.first);
            if (item == registry.menu.end()) {
                continue;
            }
            Score& score = scores[item->second.restaurant];
            score.qty += selected.second;
            score.revenue += item->second.price * selected.second;
        }
    }
    vector<pair<string, Score>> ranked(scores.begin(), scores.end());
    sort(ranked.begin(), ranked.end(), [](const auto& left, const auto& right) {
        if (left.second.qty != right.second.qty) {
            return left.second.qty > right.second.qty;
        }
        if (left.second.revenue != right.second.revenue) {
            return left.second.revenue > right.second.revenue;
        }
        return left.first < right.first;
    });
    return ranked;
}

vector<pair<string, Score>> top_k(const vector<pair<string, Score>>& ranked, i64 k) {
    vector<pair<string, Score>> rows;
    for (const auto& entry : ranked) {
        if (static_cast<i64>(rows.size()) >= k) {
            break;
        }
        rows.push_back(entry);
    }
    return rows;
}

vector<Item> filter_items(const Registry& registry, i64 max_price, i64 min_prep) {
    vector<Item> matches;
    for (const auto& entry : registry.menu) {
        const Item& item = entry.second;
        if (item.price <= max_price && item.prep >= min_prep) {
            matches.push_back(item);
        }
    }
    sort(matches.begin(), matches.end(), [](const Item& left, const Item& right) {
        if (left.price != right.price) {
            return left.price < right.price;
        }
        return left.item_id < right.item_id;
    });
    return matches;
}

vector<string> leaderboard(const Registry& registry, i64 k) {
    vector<pair<string, Score>> rows = top_k(rank_restaurants(registry), k);
    if (rows.empty()) {
        throw DomainError{Status::Empty};
    }
    vector<Item> catalog = filter_items(registry, 10000, 0);
    vector<i64> prices;
    for (const Item& item : catalog) {
        prices.push_back(item.price);
    }
    return render_leaderboard(rows, menu_stats(prices));
}

}  // namespace engine
