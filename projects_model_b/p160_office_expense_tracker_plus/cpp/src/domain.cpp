#include "common.hpp"

using namespace std;
using namespace engine;

Status engine::validate_amount(i64 value) {
    return value >= 0 && value <= MAX_AMOUNT ? Status::Ok : Status::BadArg;
}

Expense engine::build_expense(const string &expense_id, const string &category,
                              i64 amount_cents, i64 revision) {
    if (expense_id.empty() || category.empty() || validate_amount(amount_cents) != Status::Ok) {
        throw CommandError("ARG");
    }
    Expense record;
    record.expense_id = expense_id;
    record.category = category;
    record.amount_cents = amount_cents;
    record.revision = revision;
    return record;
}

bool engine::is_over_budget(i64 spend_cents, i64 limit_cents) {
    return limit_cents != UNSET_BUDGET && spend_cents > limit_cents;
}

string engine::budget_label(i64 limit_cents) {
    return limit_cents == UNSET_BUDGET ? string("NONE") : to_string(limit_cents);
}
