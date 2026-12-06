#include "app.hpp"

std::string category_report(Store &store, const std::string &cat) {
    std::vector<Item *> rows = by_category(store, cat);
    long long count = match_count(rows);
    if (count == 0) {
        return "CAT " + cat + " 0 0 0 0 0 0";
    }
    long long total = 0;
    long long mood = 0;
    long long best = -1;
    for (std::size_t idx = 0; idx < rows.size(); idx += 1) {
        Item *item = rows[idx];
        total = total + item->score;
        mood = mood + item->sent;
        if (item->score > best) {
            best = item->score;
        }
    }
    long long avg = trunc_div(total, count);
    long long avg_mood = trunc_div(mood, count);
    std::string out = "CAT " + cat;
    out += " " + std::to_string(count);
    out += " " + std::to_string(total);
    out += " " + std::to_string(avg);
    out += " " + std::to_string(best);
    out += " " + std::to_string(mood);
    out += " " + std::to_string(avg_mood);
    return out;
}

long long median_score(Store &store) {
    std::vector<Item *> rows = score_order(store);
    std::size_t n = rows.size();
    if (n == 0) {
        return 0;
    }
    if (n % 2 == 1) {
        return rows[n / 2]->score;
    }
    long long left = rows[n / 2 - 1]->score;
    long long right = rows[n / 2]->score;
    return trunc_div(left + right, 2);
}

long long distinct_categories(Store &store) {
    long long seen = 0;
    for (int idx = 0; idx < 8; idx += 1) {
        std::vector<Item *> rows = by_category(store, CATEGORIES[idx]);
        if (match_count(rows) > 0) {
            seen = seen + 1;
        }
    }
    return seen;
}

std::string global_report(Store &store) {
    std::vector<Item *> rows = all_items(store);
    long long n = store_size(store);
    long long total = 0;
    for (std::size_t idx = 0; idx < rows.size(); idx += 1) {
        total = total + rows[idx]->score;
    }
    long long avg = trunc_div(total, n);
    long long med = median_score(store);
    long long views = total_views(store);
    long long cats = distinct_categories(store);
    std::string out = "STATS " + std::to_string(n);
    out += " " + std::to_string(total);
    out += " " + std::to_string(avg);
    out += " " + std::to_string(med);
    out += " " + std::to_string(views);
    out += " " + std::to_string(cats);
    return out;
}
