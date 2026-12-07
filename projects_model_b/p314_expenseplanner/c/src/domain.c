#include "common.h"

void dom_make_expense(Expense *expense, int64_t ident, const char *period,
                      const char *category, int64_t amount, int64_t day,
                      int64_t essential) {
    expense->ident = ident;
    snprintf(expense->period, sizeof(expense->period), "%s", period);
    snprintf(expense->category, sizeof(expense->category), "%s", category);
    expense->amount = amount;
    expense->day = day;
    expense->essential = essential;
}

bool dom_invariants_hold(const Expense *expense) {
    if (expense->ident < 1 || expense->amount < 0 || expense->day < 1 ||
        expense->day > 31) {
        return false;
    }
    if (expense->essential != 0 && expense->essential != 1) {
        return false;
    }
    for (size_t index = 0; expense->category[index] != '\0'; ++index) {
        if (expense->category[index] >= 'A' && expense->category[index] <= 'Z') {
            return false;
        }
    }
    return true;
}

void dom_row_line(const Expense *expense, char *buffer, size_t capacity) {
    snprintf(buffer, capacity, "ROW %" PRId64 " %s %" PRId64 " %" PRId64 " %" PRId64,
             expense->ident, expense->category, expense->amount, expense->day,
             expense->essential);
}

const char *dom_budget_status(int64_t total, bool has_limit, int64_t limit) {
    if (!has_limit) {
        return "NO_BUDGET";
    }
    if (total < limit) {
        return "UNDER";
    }
    if (total == limit) {
        return "AT";
    }
    return "OVER";
}

bool dom_utilization_bps(int64_t total, bool has_limit, int64_t limit, int64_t *out) {
    if (!has_limit) {
        return false;
    }
    if (limit == 0) {
        *out = total == 0 ? 0 : 10000;
    } else {
        *out = total * 10000 / limit;
    }
    return true;
}
