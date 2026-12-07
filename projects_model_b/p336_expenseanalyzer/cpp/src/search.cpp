#include "common.hpp"

using namespace std;
using namespace engine;

vector<Expense> engine::filterRecords(const vector<Expense> &records,
                                      const string &category, i64 low, i64 high) {
    vector<Expense> chosen;
    for (const Expense &item : records) {
        if (category != "*" && item.category != category) {
            continue;
        }
        if (item.amount < low || item.amount > high) {
            continue;
        }
        chosen.push_back(item);
    }
    sort(chosen.begin(), chosen.end(), [](const Expense &left, const Expense &right) {
        if (left.amount != right.amount) {
            return left.amount < right.amount;
        }
        return left.recordId < right.recordId;
    });
    return chosen;
}

vector<CategoryRow> engine::rankCategories(
    const unordered_map<string, pair<i64, int>> &cells, int limit) {
    vector<CategoryRow> rows;
    for (const auto &entry : cells) {
        rows.push_back({entry.first, entry.second.first, entry.second.second});
    }
    sort(rows.begin(), rows.end(), [](const CategoryRow &left, const CategoryRow &right) {
        if (left.total != right.total) {
            return left.total > right.total;
        }
        return left.category < right.category;
    });
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}

vector<i64> engine::collectAmounts(const vector<Expense> &records) {
    vector<i64> values;
    values.reserve(records.size());
    for (const Expense &item : records) {
        values.push_back(item.amount);
    }
    return values;
}
