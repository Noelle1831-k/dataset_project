#include "common.h"

#define AMOUNT_MAX 1000000000LL
#define DAY_MIN 1
#define DAY_MAX 366
#define BPS 10000LL
#define WATCH_BPS 9000LL

void dom_classify(int64_t spent, bool budgeted, int64_t limit_cents,
                  char *status, int64_t *used_bps) {
    if (!budgeted) {
        snprintf(status, 16, "UNBUDGETED");
        *used_bps = 0;
        return;
    }
    if (limit_cents == 0) {
        *used_bps = spent == 0 ? 0 : BPS;
    } else {
        *used_bps = (spent * BPS) / limit_cents;
    }
    if (spent > limit_cents) {
        snprintf(status, 16, "OVER");
    } else if (*used_bps >= WATCH_BPS) {
        snprintf(status, 16, "WATCH");
    } else {
        snprintf(status, 16, "OK");
    }
}

bool dom_expense_valid(const Expense *expense) {
    if (expense->amount < 0 || expense->amount > AMOUNT_MAX) {
        return false;
    }
    if (expense->day < DAY_MIN || expense->day > DAY_MAX) {
        return false;
    }
    size_t id_length = strlen(expense->ident);
    size_t cat_length = strlen(expense->category);
    if (id_length < 1 || id_length > 16 || cat_length < 1 || cat_length > 16) {
        return false;
    }
    if (expense->category[0] < 'a' || expense->category[0] > 'z') {
        return false;
    }
    for (size_t i = 0; i < id_length; ++i) {
        char ch = expense->ident[i];
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')
              || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-')) {
            return false;
        }
    }
    for (size_t i = 0; i < cat_length; ++i) {
        char ch = expense->category[i];
        if ((ch < 'a' || ch > 'z') && (ch < '0' || ch > '9') && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}
