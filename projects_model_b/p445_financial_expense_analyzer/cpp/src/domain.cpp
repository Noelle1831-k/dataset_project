#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void dom_classify(i64 spent, bool budgeted, i64 limit_cents, string &status, i64 &used_bps) {
    if (!budgeted) {
        status = "UNBUDGETED";
        used_bps = 0;
        return;
    }
    if (limit_cents == 0) {
        used_bps = spent == 0 ? 0 : kBps;
    } else {
        used_bps = (spent * kBps) / limit_cents;
    }
    if (spent > limit_cents) {
        status = "OVER";
    } else if (used_bps >= kWatchBps) {
        status = "WATCH";
    } else {
        status = "OK";
    }
}

bool dom_expense_invariants(const Expense &expense) {
    if (expense.amount < 0 || expense.amount > kAmountMax) {
        return false;
    }
    if (expense.day < kDayMin || expense.day > kDayMax) {
        return false;
    }
    return lex_valid_ident(expense.ident) && lex_valid_category(expense.category);
}

}  // namespace engine
