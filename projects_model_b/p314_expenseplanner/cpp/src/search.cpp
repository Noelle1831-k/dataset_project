#include "common.hpp"

using namespace std;
using namespace engine;

static i64 primaryValue(const Expense& row, const string& sortKey) {
    if (sortKey == "amount") {
        return row.amount;
    }
    if (sortKey == "day") {
        return row.day;
    }
    return row.ident;
}

vector<string> engine::searchFilter(const Registry& registry, const string& period,
                                    const FilterOptions& options) {
    vector<Expense> kept;
    for (const Expense& row : registry.periodRows(period)) {
        if (options.hasCategory && row.category != options.category) {
            continue;
        }
        if (options.hasMin && row.amount < options.min) {
            continue;
        }
        if (options.hasMax && row.amount > options.max) {
            continue;
        }
        kept.push_back(row);
    }
    if (kept.empty()) {
        return {"NONE"};
    }
    bool descending = options.order == "desc";
    sort(kept.begin(), kept.end(), [&](const Expense& left, const Expense& right) {
        if (options.sort == "id") {
            return descending ? left.ident > right.ident : left.ident < right.ident;
        }
        i64 leftValue = primaryValue(left, options.sort);
        i64 rightValue = primaryValue(right, options.sort);
        if (leftValue != rightValue) {
            return descending ? leftValue > rightValue : leftValue < rightValue;
        }
        return left.ident < right.ident;
    });
    if (options.hasLimit && static_cast<i64>(kept.size()) > options.limit) {
        kept.resize(static_cast<size_t>(options.limit));
    }
    vector<string> lines;
    for (const Expense& row : kept) {
        lines.push_back(domRowLine(row));
    }
    return lines;
}
