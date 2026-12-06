#include "app.hpp"

using namespace std;

void cmd_set_budget(LedgerStore& store, const string& cat, ll cents, vector<string>& out) {
    store.budgets[cat] = cents;
    out.push_back("OK BUDGET " + cat + " " + to_string(cents));
}

void cmd_add_expense(LedgerStore& store, const string& cat, ll cents, const string& label, vector<string>& out) {
    ll eid = store.next_id;
    store.next_id += 1;
    store.expenses.push_back(Expense{eid, cat, cents, label, true});
    store_apply_delta(store, cat, cents, 1);
    history_record(store, true, eid);
    out.push_back("OK ADD " + to_string(eid));
    auto bit = store.budgets.find(cat);
    if (bit != store.budgets.end() && store.cat_totals[cat] > bit->second) {
        out.push_back(
            "ALERT OVER_BUDGET " + cat + " " +
            to_string(store.cat_totals[cat]) + "/" + to_string(bit->second)
        );
    }
}

void cmd_delete_expense(LedgerStore& store, ll eid, vector<string>& out) {
    Expense *exp = store_get_expense(store, eid);
    if (exp == nullptr || !exp->active) {
        out.push_back("ERR NOT_FOUND");
        return;
    }
    exp->active = false;
    store_apply_delta(store, exp->category, -exp->cents, -1);
    history_record(store, false, eid);
    out.push_back("OK DEL " + to_string(eid));
}
