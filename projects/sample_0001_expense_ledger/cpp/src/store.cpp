#include "app.hpp"

using namespace std;

void store_init(LedgerStore& store) {
    store.next_id = 1;
    store.expenses.clear();
    store.budgets.clear();
    store.cat_totals.clear();
    store.undo_stack.clear();
    store.total_cents = 0;
    store.active_count = 0;
}

Expense *store_get_expense(LedgerStore& store, ll eid) {
    if (eid < 1 || (size_t)eid > store.expenses.size()) {
        return nullptr;
    }
    return &store.expenses[eid - 1];
}

void store_apply_delta(LedgerStore& store, const string& cat, ll delta, ll count_delta) {
    store.cat_totals[cat] += delta;
    store.total_cents += delta;
    store.active_count += count_delta;
}
