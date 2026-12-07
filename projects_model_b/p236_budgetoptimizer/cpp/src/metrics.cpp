#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::median(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    size_t size = values.size();
    if (size % 2 == 1) {
        return values[size / 2];
    }
    return (values[size / 2 - 1] + values[size / 2]) / 2;
}

i64 engine::percentile(const vector<i64> &values, int pct) {
    if (values.empty()) {
        return 0;
    }
    size_t index = ((values.size() - 1) * static_cast<size_t>(pct)) / 100;
    return values[index];
}

string engine::formatRow(const Category &category) {
    char line[192];
    snprintf(line, sizeof(line),
             "ROW name=%s budget=%lld spent=%lld util=%lld status=%s count=%lld",
             category.name.c_str(), static_cast<long long>(category.budget),
             static_cast<long long>(category.spent),
             static_cast<long long>(category.util()), category.status(),
             static_cast<long long>(category.count));
    return string(line);
}

string engine::rankLine(int position, const Category &category, i64 value) {
    char line[192];
    snprintf(line, sizeof(line), "RANK %d name=%s value=%lld spent=%lld budget=%lld util=%lld",
             position, category.name.c_str(), static_cast<long long>(value),
             static_cast<long long>(category.spent),
             static_cast<long long>(category.budget),
             static_cast<long long>(category.util()));
    return string(line);
}

vector<string> engine::buildReport(const OperationEngine &engine) {
    const Registry &repo = engine.repo;
    vector<i64> budgets = repo.budgets();
    i64 budgetTotal = repo.totalBudget();
    i64 spentTotal = repo.totalSpent();
    char header[256];
    snprintf(header, sizeof(header),
             "REPORT cats=%d income=%lld budget=%lld spent=%lld remaining=%lld "
             "util=%lld median=%lld p90=%lld over=%d",
             static_cast<int>(repo.count()), static_cast<long long>(engine.income),
             static_cast<long long>(budgetTotal), static_cast<long long>(spentTotal),
             static_cast<long long>(engine.income - spentTotal),
             static_cast<long long>(utilBp(spentTotal, budgetTotal)),
             static_cast<long long>(median(budgets)),
             static_cast<long long>(percentile(budgets, 90)),
             static_cast<int>(repo.overCount()));
    vector<string> lines{header};
    vector<const Category *> over;
    for (const auto &entry : repo.items) {
        if (entry.second.overspend() > 0) {
            over.push_back(&entry.second);
        }
    }
    sort(over.begin(), over.end(), [](const Category *left, const Category *right) {
        i64 leftValue = left->overspend();
        i64 rightValue = right->overspend();
        if (leftValue != rightValue) {
            return leftValue > rightValue;
        }
        return left->name < right->name;
    });
    size_t limit = min(over.size(), static_cast<size_t>(ADVICE_LIMIT));
    for (size_t index = 0; index < limit; ++index) {
        const Category *item = over[index];
        char line[160];
        snprintf(line, sizeof(line), "ADVICE name=%s overspend=%lld cut=%lld",
                 item->name.c_str(), static_cast<long long>(item->overspend()),
                 static_cast<long long>(item->overspend()));
        lines.push_back(line);
    }
    return lines;
}
