#include "app.hpp"

void record_add(State &state, const std::string &op, const std::string &ident) {
    LedgerAction act;
    act.op = op;
    act.ident = ident;
    act.has_prev = false;
    act.prev = 0;
    state.ledger.push_back(act);
}

void record_delete(State &state, const Entry &entry) {
    LedgerAction act;
    act.op = "DEL";
    act.old = entry;
    act.has_prev = false;
    act.prev = 0;
    state.ledger.push_back(act);
}

void record_goal(State &state, const std::string &cat, bool has_prev, long long prev) {
    LedgerAction act;
    act.op = "GOAL";
    act.cat = cat;
    act.has_prev = has_prev;
    act.prev = prev;
    state.ledger.push_back(act);
}

std::string undo(State &state) {
    if (state.ledger.empty()) {
        return "ERR UNDO_EMPTY";
    }
    LedgerAction act = state.ledger.back();
    state.ledger.pop_back();
    if (act.op == "INCOME" || act.op == "EXPENSE") {
        state.entries.erase(act.ident);
    } else if (act.op == "DEL") {
        add_entry(state, act.old);
    } else if (act.op == "GOAL") {
        if (act.has_prev) {
            state.goals[act.cat] = act.prev;
        } else {
            state.goals.erase(act.cat);
        }
    }
    return "OK UNDO " + act.op;
}
