#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::percentile(const vector<i64>& values, int percent) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t index = (ordered.size() - 1) * static_cast<size_t>(percent) / 100;
    return ordered[index];
}

Report engine::calculate(const Registry& registry, const User& user) {
    vector<i64> spends;
    for (const auto& entry : user.budgets) {
        i64 value = user.spends.count(entry.first) != 0
                        ? user.spends.at(entry.first) : 0;
        spends.push_back(value);
    }
    i64 spent = registry.totalSpent(user);
    i64 totalLimit = registry.totalLimit(user);
    Report report;
    report.income = user.income;
    report.spent = spent;
    report.remaining = user.income - spent;
    report.target = user.income * user.savings / 10000;
    if (totalLimit > 0) {
        report.utilization = spent * 10000 / totalLimit;
    } else {
        report.utilization = spent > 0 ? 10000 : 0;
    }
    report.mean = spends.empty() ? 0 : spent / static_cast<i64>(spends.size());
    report.median = percentile(spends, 50);
    report.p95 = percentile(spends, 95);
    for (const auto& entry : user.budgets) {
        i64 value = user.spends.count(entry.first) != 0
                        ? user.spends.at(entry.first) : 0;
        if (value > entry.second) ++report.over;
    }
    i64 allocation = spent * 10000 / user.income;
    if (spent > user.income) report.status = "DEFICIT";
    else if (allocation >= 9000) report.status = "CRITICAL";
    else if (allocation >= 7000) report.status = "WATCH";
    else report.status = "HEALTHY";
    return report;
}

string engine::renderReport(const string& uid, const Report& report) {
    return "REPORT id=" + uid + " income=" + to_string(report.income) +
           " spent=" + to_string(report.spent) +
           " remaining=" + to_string(report.remaining) +
           " target=" + to_string(report.target) +
           " util=" + to_string(report.utilization) +
           " mean=" + to_string(report.mean) +
           " median=" + to_string(report.median) +
           " p95=" + to_string(report.p95) +
           " over=" + to_string(report.over) +
           " status=" + report.status;
}
