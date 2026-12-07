#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

string OperationEngine::register_expense(const string &ident, const string &category,
                                         i64 amount, int day, vector<string> &lines) {
    if (registry.find(ident) != nullptr) {
        return "ERR DUPLICATE";
    }
    Expense expense{ident, category, amount, day};
    if (!dom_expense_invariants(expense)) {
        return "ERR BAD_AMOUNT";
    }
    registry.add(expense);
    Snapshot snap;
    snap.action = "REGISTER";
    snap.ident = ident;
    journal.record(snap);
    lines.push_back("OK REGISTER " + ident);
    return "";
}

string OperationEngine::update_expense(const string &ident, i64 amount, int day,
                                       vector<string> &lines) {
    Expense *expense = registry.find(ident);
    if (expense == nullptr) {
        return "ERR NOT_FOUND";
    }
    Snapshot snap;
    snap.action = "UPDATE";
    snap.ident = ident;
    snap.amount = expense->amount;
    snap.day = expense->day;
    journal.record(snap);
    registry.update(ident, amount, day);
    lines.push_back("OK UPDATE " + ident);
    return "";
}

string OperationEngine::remove_expense(const string &ident, vector<string> &lines) {
    Expense old;
    if (!registry.remove(ident, old)) {
        return "ERR NOT_FOUND";
    }
    Snapshot snap;
    snap.action = "REMOVE";
    snap.ident = old.ident;
    snap.category = old.category;
    snap.amount = old.amount;
    snap.day = old.day;
    journal.record(snap);
    lines.push_back("OK REMOVE " + ident);
    return "";
}

string OperationEngine::set_budget(const string &category, i64 limit_cents,
                                   vector<string> &lines) {
    i64 old_limit = 0;
    bool had_budget = registry.budget(category, old_limit);
    Snapshot snap;
    snap.action = "BUDGET";
    snap.category = category;
    snap.had_budget = had_budget;
    snap.limit_cents = had_budget ? old_limit : 0;
    journal.record(snap);
    registry.set_budget(category, limit_cents);
    lines.push_back("OK BUDGET " + category + " " + to_string(limit_cents));
    return "";
}

string OperationEngine::rollback(i64 steps, vector<string> &lines) {
    if (steps > static_cast<i64>(journal.size())) {
        return "ERR NO_HISTORY";
    }
    i64 applied = journal.rollback(steps, registry);
    lines.push_back("OK ROLLBACK " + to_string(applied) + " " + to_string(journal.size()));
    return "";
}

BudgetAlert ops_alert(const Registry &registry, const string &category) {
    BudgetAlert alert;
    alert.category = category;
    alert.spent = registry.category_total(category);
    alert.budgeted = registry.budget(category, alert.limit_cents);
    dom_classify(alert.spent, alert.budgeted, alert.limit_cents, alert.status, alert.used_bps);
    if (alert.budgeted && alert.spent > alert.limit_cents) {
        alert.over = alert.spent - alert.limit_cents;
    }
    return alert;
}

}  // namespace engine
