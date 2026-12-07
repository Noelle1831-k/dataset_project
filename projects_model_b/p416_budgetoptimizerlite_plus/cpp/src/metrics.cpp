#include "common.hpp"
using namespace std;
using namespace engine;

Summary engine::summarize(const Plan &plan) {
    Summary result{plan.income, 0, 0, 0, plan.goal, 0, 0, "", {}};
    for (const Transaction &entry : plan.records) {
        if (entry.kind == "income") {
            result.income += entry.amount;
        } else if (entry.kind == "expense") {
            result.expenses += entry.amount;
            result.categories[entry.category] += entry.amount;
        }
    }
    result.remaining = result.income - result.expenses;
    result.savings = savingsCredit(result.remaining, plan.goal);
    result.progress = plan.goal == 0 ? 10000 : (result.savings * 10000) / plan.goal;
    result.utilization = result.income > 0 ? (result.expenses * 10000) / result.income : 0;
    result.status = classifyStatus(result.income, result.expenses, plan.goal, result.savings);
    return result;
}

i64 engine::metricValue(const Plan &plan, const string &metric) {
    Summary values = summarize(plan);
    if (metric == "expenses") return values.expenses;
    if (metric == "savings") return values.savings;
    if (metric == "utilization") return values.utilization;
    return values.remaining;
}

vector<string> engine::reportLines(const Plan &plan) {
    Summary values = summarize(plan);
    string head = "REPORT id=" + plan.id + " income=" + to_string(values.income) +
                  " expenses=" + to_string(values.expenses) +
                  " remaining=" + to_string(values.remaining) +
                  " savings=" + to_string(values.savings) +
                  " goal=" + to_string(values.goal) +
                  " progress_bp=" + to_string(values.progress) +
                  " utilization_bp=" + to_string(values.utilization) +
                  " status=" + values.status +
                  " txns=" + to_string(plan.records.size());
    vector<string> lines{head};
    map<string, i64> counts;
    for (const Transaction &entry : plan.records) {
        if (entry.kind == "expense") counts[entry.category] += 1;
    }
    for (const auto &item : values.categories) {
        lines.push_back("CATEGORY id=" + plan.id + " category=" + item.first +
                        " expenses=" + to_string(item.second) +
                        " count=" + to_string(counts[item.first]));
    }
    return lines;
}
