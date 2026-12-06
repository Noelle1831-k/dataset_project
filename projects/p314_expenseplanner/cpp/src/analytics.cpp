#include "app.hpp"

namespace ep {

struct CategoryStat {
    std::string category;
    long long total = 0;
    int count = 0;
    long long limit = -1;
    std::string status = "OK";
};

long long medianAmount(const std::vector<Expense> &expenses) {
    if (expenses.empty()) {
        return 0;
    }
    std::vector<Expense> ordered = expenses;
    std::sort(ordered.begin(), ordered.end(),
        [](const Expense &left, const Expense &right) {
            if (left.amount != right.amount) {
                return left.amount < right.amount;
            }
            return left.id < right.id;
        });
    std::size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle].amount;
    }
    return (ordered[middle - 1].amount + ordered[middle].amount) / 2;
}

std::vector<std::string> runReport(const Store &store, const Command &command) {
    std::vector<Expense> expenses = collectExpenses(store, "ALL",
                                                    command.start, command.end);
    int count = static_cast<int>(expenses.size());
    long long total = 0;
    long long maximum = 0;
    std::map<std::string, std::pair<long long, int>> totals;
    for (const Expense &expense : expenses) {
        total += expense.amount;
        if (expense.amount > maximum) {
            maximum = expense.amount;
        }
        totals[expense.category].first += expense.amount;
        totals[expense.category].second += 1;
    }
    long long average = count > 0 ? total / count : 0;
    long long median = medianAmount(expenses);
    std::vector<CategoryStat> categories;
    int overBudget = 0;
    for (const auto &entry : totals) {
        CategoryStat stat;
        stat.category = entry.first;
        stat.total = entry.second.first;
        stat.count = entry.second.second;
        stat.limit = storeGetBudget(store, stat.category);
        if (stat.limit >= 0 && stat.total > stat.limit) {
            stat.status = "OVER";
            overBudget += 1;
        }
        categories.push_back(stat);
    }
    std::sort(categories.begin(), categories.end(),
        [](const CategoryStat &left, const CategoryStat &right) {
            if (left.total != right.total) {
                return left.total > right.total;
            }
            return left.category < right.category;
        });
    std::vector<std::string> lines;
    lines.push_back("REPORT " + std::to_string(count) + " " +
        std::to_string(total) + " " + std::to_string(average) + " " +
        std::to_string(median) + " " + std::to_string(maximum) + " " +
        std::to_string(overBudget) + " " +
        std::to_string(categories.size()));
    for (const CategoryStat &stat : categories) {
        lines.push_back("CAT " + stat.category + " " + std::to_string(stat.total) +
            " " + std::to_string(stat.count) + " " + std::to_string(stat.limit) +
            " " + stat.status);
    }
    return lines;
}

}  // namespace ep
