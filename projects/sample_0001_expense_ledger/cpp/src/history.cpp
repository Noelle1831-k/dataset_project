#include "app.hpp"

using namespace std;

void history_record(LedgerStore& store, bool is_add, ll eid) {
    store.undo_stack.push_back(UndoAction{is_add, eid});
}

void history_revert_last(LedgerStore& store, vector<string>& out) {
    if (store.undo_stack.empty()) {
        out.push_back("ERR EMPTY_UNDO");
        return;
    }
    UndoAction act = store.undo_stack.back();
    store.undo_stack.pop_back();
    Expense *exp = store_get_expense(store, act.expense_id);
    if (exp == nullptr) {
        out.push_back("ERR NOT_FOUND");
        return;
    }
    if (act.is_add) {
        exp->active = false;
        store_apply_delta(store, exp->category, -exp->cents, -1);
        out.push_back("OK UNDO ADD " + to_string(exp->id));
    } else {
        exp->active = true;
        store_apply_delta(store, exp->category, exp->cents, 1);
        out.push_back("OK UNDO DEL " + to_string(exp->id));
    }
}
