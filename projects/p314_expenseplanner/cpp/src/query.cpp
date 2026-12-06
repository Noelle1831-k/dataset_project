#include "app.hpp"

namespace ep {

std::vector<Expense> collectExpenses(const Store &store,
                                     const std::string &category,
                                     int start, int end) {
    std::vector<Expense> result;
    const bool matchAll = category == "ALL";
    for (const Expense &expense : storeAll(store)) {
        if (expense.day < start || expense.day > end) {
            continue;
        }
        if (!matchAll && expense.category != category) {
            continue;
        }
        result.push_back(expense);
    }
    return result;
}

std::vector<Expense> orderForQuery(const std::vector<Expense> &expenses) {
    std::vector<Expense> ordered = expenses;
    std::sort(ordered.begin(), ordered.end(),
        [](const Expense &left, const Expense &right) {
            if (left.day != right.day) {
                return left.day < right.day;
            }
            if (left.amount != right.amount) {
                return left.amount > right.amount;
            }
            return left.id < right.id;
        });
    return ordered;
}

std::string formatExpense(const Expense &expense) {
    return "EXP " + std::to_string(expense.id) + " " + expense.category + " " +
           std::to_string(expense.amount) + " " + std::to_string(expense.day);
}

std::vector<std::string> runQuery(const Store &store, const Command &command) {
    std::vector<Expense> ordered = orderForQuery(
        collectExpenses(store, command.category, command.start, command.end));
    std::vector<std::string> lines;
    lines.push_back("OK " + std::to_string(ordered.size()));
    for (const Expense &expense : ordered) {
        lines.push_back(formatExpense(expense));
    }
    return lines;
}

}  // namespace ep
