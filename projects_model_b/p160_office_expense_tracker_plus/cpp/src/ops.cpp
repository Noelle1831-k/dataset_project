#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

void OperationEngine::commit() {
    registry_.bump_revision();
}

string OperationEngine::register_expense(const string &expense_id, const string &category, i64 amount) {
    if (registry_.contains(expense_id)) {
        throw CommandError("DUPLICATE");
    }
    Expense record = build_expense(expense_id, category, amount, registry_.revision() + 1);
    journal_.record(registry_);
    registry_.add(record);
    commit();
    return "OK REGISTER id=" + expense_id + " category=" + category +
           " amount_cents=" + to_string(amount) + " count=" + to_string(registry_.active_count());
}

string OperationEngine::update_expense(const string &expense_id, i64 amount,
                                       const string &category, bool change_category) {
    const Expense &old = registry_.require(expense_id);
    string next_category = change_category ? category : old.category;
    Expense record = build_expense(expense_id, next_category, amount, registry_.revision() + 1);
    journal_.record(registry_);
    registry_.add(record);
    commit();
    return "OK UPDATE id=" + expense_id + " amount_cents=" + to_string(amount) +
           " category=" + next_category + " count=" + to_string(registry_.active_count());
}

string OperationEngine::remove_expense(const string &expense_id) {
    registry_.require(expense_id);
    journal_.record(registry_);
    registry_.remove(expense_id);
    commit();
    return "OK REMOVE id=" + expense_id + " count=" + to_string(registry_.active_count());
}

string OperationEngine::set_budget(const string &category, i64 limit) {
    journal_.record(registry_);
    registry_.set_budget(category, limit);
    commit();
    i64 spend = registry_.spend_for(category);
    int over = is_over_budget(spend, limit) ? 1 : 0;
    return "OK BUDGET category=" + category + " limit_cents=" + to_string(limit) +
           " spend_cents=" + to_string(spend) + " over_budget=" + to_string(over);
}

string OperationEngine::rollback(int steps) {
    int actual = journal_.rollback(registry_, steps);
    return "ROLLBACK restored=" + to_string(actual) + " rev=" + to_string(registry_.revision()) +
           " count=" + to_string(registry_.active_count());
}
