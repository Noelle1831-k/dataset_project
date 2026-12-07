#include "app.hpp"

/* Undo stack replaying the inverse of every successful mutation. */

void record_add(std::vector<Action> &hist, int eid) {
    Action action;
    action.kind = "ADD";
    action.eid = eid;
    action.old_amount = 0;
    action.cat = "";
    action.had = false;
    action.prev = 0;
    hist.push_back(action);
}

void record_update(std::vector<Action> &hist, int eid, ll old_amount) {
    Action action;
    action.kind = "UPD";
    action.eid = eid;
    action.old_amount = old_amount;
    action.cat = "";
    action.had = false;
    action.prev = 0;
    hist.push_back(action);
}

void record_delete(std::vector<Action> &hist, const Expense &exp) {
    Action action;
    action.kind = "DEL";
    action.eid = exp.eid;
    action.old_amount = 0;
    action.rec = exp;
    action.cat = "";
    action.had = false;
    action.prev = 0;
    hist.push_back(action);
}

void record_budget(std::vector<Action> &hist, const std::string &cat, bool had, ll prev) {
    Action action;
    action.kind = "BUDGET";
    action.eid = 0;
    action.old_amount = 0;
    action.cat = cat;
    action.had = had;
    action.prev = prev;
    hist.push_back(action);
}

std::vector<std::string> undo(Store &store, std::vector<Action> &hist) {
    if (hist.empty()) {
        return {"ERR UNDO"};
    }
    Action action = hist.back();
    hist.pop_back();
    if (action.kind == "ADD") {
        Expense dropped;
        store_drop(store, action.eid, dropped);
    } else if (action.kind == "UPD") {
        Expense *exp = store_get(store, action.eid);
        if (exp != nullptr) {
            exp->amount = action.old_amount;
        }
    } else if (action.kind == "DEL") {
        store_put(store, action.rec);
    } else if (action.had) {
        store.budgets[action.cat] = action.prev;
    } else {
        store.budgets.erase(action.cat);
    }
    return {"OK UNDO " + action.kind};
}
