#include "common.h"

bool dom_value_ok(int64_t value) {
    return value >= 0 && value <= MAX_AMOUNT;
}

DomExpense dom_build(const char *expense_id, const char *category,
                     int64_t amount, int64_t revision) {
    DomExpense expense;
    memset(&expense, 0, sizeof(expense));
    snprintf(expense.expense_id, DOM_TOKEN_CAP, "%s", expense_id);
    snprintf(expense.category, DOM_TOKEN_CAP, "%s", category);
    expense.amount_cents = amount;
    expense.revision = revision;
    return expense;
}

bool dom_budget_defined(int64_t limit_cents) {
    return limit_cents >= 0 && limit_cents <= MAX_AMOUNT;
}

bool dom_over_budget(int64_t spend_cents, int64_t limit_cents) {
    return dom_budget_defined(limit_cents) && spend_cents > limit_cents;
}
