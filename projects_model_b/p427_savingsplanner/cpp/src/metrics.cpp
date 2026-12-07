#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::mean_floor(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 engine::median_floor(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 engine::percent_of(i64 bp) {
    return bp / 100;
}

string engine::met_income(const string &txn_id, i64 amount, i64 total_income, i64 net) {
    ostringstream out;
    out << "OK INCOME id=" << txn_id << " amount=" << amount
        << " total_income=" << total_income << " net=" << net;
    return out.str();
}

string engine::met_expense(const string &txn_id, i64 amount, i64 total_expense, i64 net) {
    ostringstream out;
    out << "OK EXPENSE id=" << txn_id << " amount=" << amount
        << " total_expense=" << total_expense << " net=" << net;
    return out.str();
}

string engine::met_goal(const Goal &goal) {
    ostringstream out;
    out << "OK GOAL id=" << goal.goal_id << " target=" << goal.target_cents
        << " due=" << goal.due_day << " status=" << goal.status();
    return out.str();
}

string engine::met_fund(const Goal &goal, i64 amount) {
    ostringstream out;
    out << "OK FUND id=" << goal.goal_id << " amount=" << amount
        << " funded=" << goal.funded_cents << " progress_bp=" << goal.progress_bp()
        << " status=" << goal.status();
    return out.str();
}

string engine::met_alert(const string &goal_id, i64 threshold) {
    ostringstream out;
    out << "ALERT THRESHOLD id=" << goal_id << " bp=" << threshold;
    return out.str();
}

string engine::met_report(const Goal &goal) {
    ostringstream out;
    out << "REPORT id=" << goal.goal_id << " target=" << goal.target_cents
        << " funded=" << goal.funded_cents << " gap=" << goal.gap_cents()
        << " progress_bp=" << goal.progress_bp() << " status=" << goal.status()
        << " due=" << goal.due_day;
    return out.str();
}

string engine::met_summary(const Registry &registry) {
    Summary summary = summarize(registry.goal_list());
    i64 aggregate_bp = 0;
    if (summary.sum_target > 0) {
        aggregate_bp = (summary.sum_funded * BP_SCALE) / summary.sum_target;
        if (aggregate_bp > BP_SCALE) {
            aggregate_bp = BP_SCALE;
        }
    }
    pair<string, i64> top = registry.top_expense_category();
    ostringstream out;
    out << "SUMMARY goals=" << registry.goal_count()
        << " target=" << summary.sum_target
        << " funded=" << summary.sum_funded
        << " gap=" << summary.sum_gap
        << " progress_bp=" << aggregate_bp
        << " mean_bp=" << mean_floor(summary.values)
        << " median_bp=" << median_floor(summary.values)
        << " complete=" << registry.complete_count()
        << " net=" << registry.net_cents()
        << " income=" << registry.income_cents
        << " expense=" << registry.expense_cents
        << " top_expense=" << top.first
        << " top_expense_amount=" << top.second;
    return out.str();
}

string engine::met_rollback(i64 steps, i64 restored, size_t goal_count, i64 net) {
    ostringstream out;
    out << "ROLLBACK n=" << steps << " restored=" << restored
        << " goals=" << goal_count << " net=" << net;
    return out.str();
}
