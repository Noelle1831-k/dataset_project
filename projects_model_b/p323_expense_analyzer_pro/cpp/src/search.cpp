#include "common.hpp"

using namespace std;

namespace engine {

vector<Expense> srch_filter(const Registry &reg, const Scope &scope) {
    vector<Expense> rows;
    for (const Expense &rec : reg_live_records(reg)) {
        if (in_scope(rec, scope)) {
            rows.push_back(rec);
        }
    }
    return rows;
}

RankResult srch_rank(const Registry &reg, i64 k) {
    RankResult result;
    result.total = 0;
    unordered_map<string, i64> totals = reg_spend_by_category(reg);
    result.categories = totals.size();
    vector<pair<string, i64>> pairs;
    for (const auto &item : totals) {
        pairs.push_back(item);
        result.total += item.second;
    }
    sort(pairs.begin(), pairs.end(), [](const pair<string, i64> &a, const pair<string, i64> &b) {
        if (a.second != b.second) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });
    size_t limit = min(pairs.size(), static_cast<size_t>(k));
    for (size_t i = 0; i < limit; i += 1) {
        RankRow row;
        row.rank = static_cast<i64>(i) + 1;
        row.name = pairs[i].first;
        row.cents = pairs[i].second;
        row.share = result.total > 0 ? row.cents * 10000 / result.total : 0;
        result.rows.push_back(row);
    }
    return result;
}

i64 srch_scan_days(const vector<Expense> &rows) {
    i64 best = 0;
    for (const Expense &rec : rows) {
        if (rec.day > best) {
            best = rec.day;
        }
    }
    return best;
}

}  // namespace engine
