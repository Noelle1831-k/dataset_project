#include "app.h"

void do_income(State *state, char **toks, char *out, size_t cap) {
    Entry entry;
    long long cents = 0;
    if (!valid_id(toks[1])) {
        snprintf(out, cap, "ERR DOMAIN");
        return;
    }
    if (!to_cents(toks[2], &cents)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (cents < 0 || cents > MAX_CENTS) {
        snprintf(out, cap, "ERR DOMAIN");
        return;
    }
    if (find_entry(state, toks[1]) != NULL) {
        snprintf(out, cap, "ERR DUP");
        return;
    }
    memset(&entry, 0, sizeof(entry));
    snprintf(entry.id, sizeof(entry.id), "%.12s", toks[1]);
    snprintf(entry.kind, sizeof(entry.kind), "IN");
    snprintf(entry.cat, sizeof(entry.cat), "-");
    entry.cents = cents;
    add_entry(state, &entry);
    record_add(state, "INCOME", toks[1]);
    snprintf(out, cap, "OK INCOME %s", toks[1]);
}

void do_expense(State *state, char **toks, char *out, size_t cap) {
    Entry entry;
    long long cents = 0;
    if (!valid_id(toks[1]) || !valid_cat(toks[2])) {
        snprintf(out, cap, "ERR DOMAIN");
        return;
    }
    if (!to_cents(toks[3], &cents)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (cents <= 0 || cents > MAX_CENTS) {
        snprintf(out, cap, "ERR DOMAIN");
        return;
    }
    if (find_entry(state, toks[1]) != NULL) {
        snprintf(out, cap, "ERR DUP");
        return;
    }
    memset(&entry, 0, sizeof(entry));
    snprintf(entry.id, sizeof(entry.id), "%.12s", toks[1]);
    snprintf(entry.kind, sizeof(entry.kind), "OUT");
    snprintf(entry.cat, sizeof(entry.cat), "%.16s", toks[2]);
    entry.cents = cents;
    add_entry(state, &entry);
    record_add(state, "EXPENSE", toks[1]);
    snprintf(out, cap, "OK EXPENSE %s", toks[1]);
}

void do_del(State *state, char **toks, char *out, size_t cap) {
    Entry removed;
    memset(&removed, 0, sizeof(removed));
    if (!remove_entry(state, toks[1], &removed)) {
        snprintf(out, cap, "ERR MISSING");
        return;
    }
    record_delete(state, &removed);
    snprintf(out, cap, "OK DEL %s", toks[1]);
}

void do_setgoal(State *state, char **toks, char *out, size_t cap) {
    long long cents = 0;
    long long prev = 0;
    long long *slot = NULL;
    int has_prev = 0;
    if (!valid_cat(toks[1])) {
        snprintf(out, cap, "ERR DOMAIN");
        return;
    }
    if (!to_cents(toks[2], &cents)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (cents <= 0 || cents > MAX_CENTS) {
        snprintf(out, cap, "ERR DOMAIN");
        return;
    }
    slot = goal_find(state, toks[1]);
    if (slot != NULL) {
        has_prev = 1;
        prev = *slot;
    }
    goal_set(state, toks[1], cents);
    record_goal(state, toks[1], has_prev, prev);
    snprintf(out, cap, "OK GOAL %s %lld", toks[1], cents);
}
