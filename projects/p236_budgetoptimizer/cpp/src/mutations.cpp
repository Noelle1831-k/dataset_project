#include "app.hpp"

std::string do_income(State &state, const std::vector<std::string> &toks) {
    const std::string &ident = toks[1];
    if (!valid_id(ident)) {
        return ERR_DOMAIN;
    }
    long long cents = 0;
    if (!to_cents(toks[2], cents)) {
        return ERR_SYNTAX;
    }
    if (cents < 0 || cents > MAX_CENTS) {
        return ERR_DOMAIN;
    }
    if (find_entry(state, ident) != NULL) {
        return ERR_DUP;
    }
    Entry entry;
    entry.id = ident;
    entry.kind = "IN";
    entry.cat = "-";
    entry.cents = cents;
    add_entry(state, entry);
    record_add(state, "INCOME", ident);
    return "OK INCOME " + ident;
}

std::string do_expense(State &state, const std::vector<std::string> &toks) {
    const std::string &ident = toks[1];
    const std::string &cat = toks[2];
    if (!valid_id(ident) || !valid_cat(cat)) {
        return ERR_DOMAIN;
    }
    long long cents = 0;
    if (!to_cents(toks[3], cents)) {
        return ERR_SYNTAX;
    }
    if (cents <= 0 || cents > MAX_CENTS) {
        return ERR_DOMAIN;
    }
    if (find_entry(state, ident) != NULL) {
        return ERR_DUP;
    }
    Entry entry;
    entry.id = ident;
    entry.kind = "OUT";
    entry.cat = cat;
    entry.cents = cents;
    add_entry(state, entry);
    record_add(state, "EXPENSE", ident);
    return "OK EXPENSE " + ident;
}

std::string do_del(State &state, const std::vector<std::string> &toks) {
    const std::string &ident = toks[1];
    Entry removed;
    if (!remove_entry(state, ident, removed)) {
        return ERR_MISSING;
    }
    record_delete(state, removed);
    return "OK DEL " + ident;
}

std::string do_setgoal(State &state, const std::vector<std::string> &toks) {
    const std::string &cat = toks[1];
    if (!valid_cat(cat)) {
        return ERR_DOMAIN;
    }
    long long cents = 0;
    if (!to_cents(toks[2], cents)) {
        return ERR_SYNTAX;
    }
    if (cents <= 0 || cents > MAX_CENTS) {
        return ERR_DOMAIN;
    }
    bool has_prev = state.goals.find(cat) != state.goals.end();
    long long prev = has_prev ? state.goals[cat] : 0;
    state.goals[cat] = cents;
    record_goal(state, cat, has_prev, prev);
    return "OK GOAL " + cat + " " + std::to_string(cents);
}
