#include "app.hpp"

/* Deterministic multi-key ordering: amount descending, then id ascending. */

bool expense_before(const Expense &left, const Expense &right) {
    if (left.amount != right.amount) {
        return left.amount > right.amount;
    }
    return left.eid < right.eid;
}

std::vector<Expense> by_amount_then_id(std::vector<Expense> items) {
    std::sort(items.begin(), items.end(), [](const Expense &left, const Expense &right) {
        return expense_before(left, right);
    });
    return items;
}

std::vector<ll> rank_amounts(const std::vector<ll> &values) {
    std::vector<ll> copy = values;
    std::sort(copy.begin(), copy.end());
    return copy;
}

/* Order first, then keep the leading slice without scanning twice. */
std::vector<Expense> top_k(std::vector<Expense> items, size_t k) {
    std::vector<Expense> ordered = by_amount_then_id(items);
    if (k >= ordered.size()) {
        return ordered;
    }
    std::vector<Expense> kept;
    size_t index = 0;
    while (index < k) {
        kept.push_back(ordered[index]);
        index += 1;
    }
    return kept;
}
