#include "app.h"

void record_add(State *state, const char *op, const char *ident) {
    LedgerAction act;
    memset(&act, 0, sizeof(act));
    act.op = OP_ADD;
    snprintf(act.name, sizeof(act.name), "%.15s", op);
    snprintf(act.id, sizeof(act.id), "%.12s", ident);
    ledger_push(state, &act);
}

void record_delete(State *state, const Entry *entry) {
    LedgerAction act;
    memset(&act, 0, sizeof(act));
    act.op = OP_DELETE;
    snprintf(act.name, sizeof(act.name), "DEL");
    act.old = *entry;
    ledger_push(state, &act);
}

void record_goal(State *state, const char *cat, int has_prev, long long prev) {
    LedgerAction act;
    memset(&act, 0, sizeof(act));
    act.op = OP_GOAL;
    snprintf(act.name, sizeof(act.name), "GOAL");
    snprintf(act.cat, sizeof(act.cat), "%.16s", cat);
    act.has_prev = has_prev;
    act.prev = prev;
    ledger_push(state, &act);
}

void undo(State *state, char *out, size_t cap) {
    LedgerAction act;
    if (state->ledger_count == 0) {
        snprintf(out, cap, "ERR UNDO_EMPTY");
        return;
    }
    state->ledger_count -= 1;
    act = state->ledger[state->ledger_count];
    if (act.op == OP_ADD) {
        remove_entry(state, act.id, NULL);
    } else if (act.op == OP_DELETE) {
        add_entry(state, &act.old);
    } else if (act.op == OP_GOAL) {
        if (act.has_prev) {
            goal_set(state, act.cat, act.prev);
        } else {
            goal_remove(state, act.cat);
        }
    }
    snprintf(out, cap, "OK UNDO %.15s", act.name);
}
