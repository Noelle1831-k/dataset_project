#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine() = default;

vector<string> OperationEngine::alert_lines(const string &category) const {
    i64 excess = overrun(repository_.spend_for(category),
                         repository_.budget_limit(category));
    if (excess > 0) {
        return {"ALERT category=" + category + " over=" + to_string(excess)};
    }
    return {};
}

vector<string> OperationEngine::register_expense(const string &ident,
                                                 const string &category,
                                                 i64 amount) {
    if (repository_.has_expense(ident)) {
        return {"ERR EXISTS"};
    }
    repository_.add_expense(build_expense(ident, category, amount));
    journal_.record_register(ident);
    vector<string> lines = {
        "OK REGISTER id=" + ident + " count=" + to_string(repository_.count())};
    vector<string> alerts = alert_lines(category);
    lines.insert(lines.end(), alerts.begin(), alerts.end());
    return lines;
}

vector<string> OperationEngine::update_expense(const string &ident,
                                               const string &category,
                                               i64 amount) {
    const Expense *found = repository_.get_expense(ident);
    if (found == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    Expense previous = *found;
    journal_.record_update(previous);
    repository_.replace_expense(build_expense(ident, category, amount));
    vector<string> lines = {
        "OK UPDATE id=" + ident + " count=" + to_string(repository_.count())};
    vector<string> alerts = alert_lines(category);
    lines.insert(lines.end(), alerts.begin(), alerts.end());
    return lines;
}

vector<string> OperationEngine::remove_expense(const string &ident) {
    const Expense *found = repository_.get_expense(ident);
    if (found == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    Expense previous = *found;
    journal_.record_remove(previous);
    repository_.delete_expense(ident);
    return {"OK REMOVE id=" + ident + " count=" + to_string(repository_.count())};
}

vector<string> OperationEngine::set_budget(const string &category, i64 limit) {
    i64 old_limit = repository_.budget_limit(category);
    journal_.record_budget(category, old_limit);
    repository_.set_budget(category, limit);
    vector<string> lines = {
        "OK BUDGET category=" + category + " limit=" + to_string(limit)};
    vector<string> alerts = alert_lines(category);
    lines.insert(lines.end(), alerts.begin(), alerts.end());
    return lines;
}

vector<string> OperationEngine::rollback(int steps) {
    int actual = journal_.rewind(repository_, steps);
    return {"OK ROLLBACK steps=" + to_string(actual) + " count=" +
            to_string(repository_.count())};
}

vector<string> OperationEngine::report(const string &category) {
    vector<string> names = repository_.category_names();
    if (!category.empty() &&
        find(names.begin(), names.end(), category) == names.end()) {
        return {"ERR NOT_FOUND"};
    }
    vector<CategoryRow> rows = build_rows(repository_, category);
    vector<i64> amounts = derive_amounts(repository_, category);
    vector<string> lines = format_report(rows);
    lines.push_back(summary_line(rows));
    lines.push_back(stats_line(amounts));
    return lines;
}

vector<string> OperationEngine::leaderboard(int width, const string &category) {
    vector<Expense> selected = collect_leaderboard(repository_, width, category);
    return format_leaderboard(selected, repository_.total_spend());
}
