#include "app.hpp"

namespace ep {

static bool rankLess(const Expense &left, const Expense &right) {
    if (left.amount != right.amount) {
        return left.amount > right.amount;
    }
    if (left.day != right.day) {
        return left.day < right.day;
    }
    return left.id < right.id;
}

std::vector<Expense> orderTop(const std::vector<Expense> &expenses) {
    std::vector<Expense> ordered;
    for (const Expense &item : expenses) {
        std::size_t position = 0;
        while (position < ordered.size()) {
            if (rankLess(item, ordered[position])) {
                break;
            }
            position += 1;
        }
        ordered.insert(ordered.begin() + static_cast<std::ptrdiff_t>(position), item);
    }
    return ordered;
}

std::vector<Expense> selectTop(const std::vector<Expense> &expenses, int count) {
    std::vector<Expense> ordered = orderTop(expenses);
    std::vector<Expense> selected;
    std::size_t index = 0;
    while (index < ordered.size() && static_cast<int>(index) < count) {
        selected.push_back(ordered[index]);
        index += 1;
    }
    return selected;
}

std::vector<std::string> runTop(const Store &store, const Command &command) {
    std::vector<Expense> candidates = collectExpenses(store, "ALL",
                                                      command.start, command.end);
    std::vector<Expense> selected = selectTop(candidates, command.k);
    std::vector<std::string> lines;
    lines.push_back("TOP " + std::to_string(selected.size()));
    for (const Expense &expense : selected) {
        lines.push_back(formatExpense(expense));
    }
    return lines;
}

}  // namespace ep
