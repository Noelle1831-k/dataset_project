#include "app.hpp"

/* Validation-heavy state transitions; every accepted mutation is recorded. */

static std::vector<std::string> fail(const char *code) {
    std::vector<std::string> lines;
    lines.push_back(std::string("ERR ") + code);
    return lines;
}

std::vector<std::string> add_expense(Store &store, std::vector<Action> &hist,
                                     const std::vector<std::string> &tokens) {
    if (tokens.size() != 5u) {
        return fail("SYNTAX");
    }
    const std::string &cat = tokens[2];
    if (!valid_cat(cat)) {
        return fail("CAT");
    }
    ll eid = 0;
    const char *code = num_error(tokens[1], MAX_ID, 1, eid);
    if (code != nullptr) {
        return fail(code);
    }
    ll amount = 0;
    code = num_error(tokens[3], MAX_AMOUNT, 0, amount);
    if (code != nullptr) {
        return fail(code);
    }
    ll day = 0;
    code = num_error(tokens[4], MAX_DAY, 1, day);
    if (code != nullptr) {
        return fail(code);
    }
    if (store_has(store, static_cast<int>(eid))) {
        return fail("DUP");
    }
    Expense exp;
    exp.eid = static_cast<int>(eid);
    exp.cat = cat;
    exp.amount = amount;
    exp.day = static_cast<int>(day);
    store_put(store, exp);
    record_add(hist, exp.eid);
    std::ostringstream out;
    out << "OK ADD " << exp.eid;
    return {out.str()};
}

std::vector<std::string> update_expense(Store &store, std::vector<Action> &hist,
                                        const std::vector<std::string> &tokens) {
    if (tokens.size() != 3u) {
        return fail("SYNTAX");
    }
    ll eid = 0;
    const char *code = num_error(tokens[1], MAX_ID, 1, eid);
    if (code != nullptr) {
        return fail(code);
    }
    ll amount = 0;
    code = num_error(tokens[2], MAX_AMOUNT, 0, amount);
    if (code != nullptr) {
        return fail(code);
    }
    Expense *exp = store_get(store, static_cast<int>(eid));
    if (exp == nullptr) {
        return fail("NOENT");
    }
    ll old = exp->amount;
    exp->amount = amount;
    record_update(hist, exp->eid, old);
    std::ostringstream out;
    out << "OK UPD " << exp->eid;
    return {out.str()};
}

std::vector<std::string> delete_expense(Store &store, std::vector<Action> &hist,
                                       const std::vector<std::string> &tokens) {
    if (tokens.size() != 2u) {
        return fail("SYNTAX");
    }
    ll eid = 0;
    const char *code = num_error(tokens[1], MAX_ID, 1, eid);
    if (code != nullptr) {
        return fail(code);
    }
    Expense dropped;
    if (!store_drop(store, static_cast<int>(eid), dropped)) {
        return fail("NOENT");
    }
    record_delete(hist, dropped);
    std::ostringstream out;
    out << "OK DEL " << dropped.eid;
    return {out.str()};
}

std::vector<std::string> set_budget(Store &store, std::vector<Action> &hist,
                                    const std::vector<std::string> &tokens) {
    if (tokens.size() != 3u) {
        return fail("SYNTAX");
    }
    const std::string &cat = tokens[1];
    if (!valid_cat(cat)) {
        return fail("CAT");
    }
    ll limit = 0;
    const char *code = num_error(tokens[2], MAX_AMOUNT, 0, limit);
    if (code != nullptr) {
        return fail(code);
    }
    bool had = store.budgets.find(cat) != store.budgets.end();
    ll prev = had ? store.budgets[cat] : 0;
    store.budgets[cat] = limit;
    record_budget(hist, cat, had, prev);
    std::ostringstream out;
    out << "OK BUDGET " << cat << " " << limit;
    return {out.str()};
}
