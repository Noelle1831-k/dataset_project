#include "app.hpp"

std::string do_add(Ledger &ledger, const std::vector<std::string> &tokens) {
    if (arity(tokens) != 6) {
        return "ERR SYNTAX";
    }
    std::string sid;
    std::string rep;
    std::string region;
    long long amount = 0;
    int units = 0;
    int month = 0;
    if (check_ident(tokens[1], sid) != "OK") {
        return "ERR ARG";
    }
    if (check_ident(tokens[2], rep) != "OK") {
        return "ERR ARG";
    }
    if (check_ident(tokens[3], region) != "OK") {
        return "ERR ARG";
    }
    std::string code = check_amount(tokens[4], AMOUNT_MAX, amount);
    if (code != "OK") {
        return code;
    }
    code = check_units(tokens[5], units);
    if (code != "OK") {
        return code;
    }
    code = check_month(tokens[6], false, month);
    if (code != "OK") {
        return code;
    }
    if (find_sale(ledger, sid) != NULL) {
        return "ERR DUP";
    }
    if (sale_count(ledger) >= MAX_SALES) {
        return "ERR FULL";
    }
    Sale rec;
    rec.id = sid;
    rec.rep = rep;
    rec.region = region;
    rec.amount = amount;
    rec.units = units;
    rec.month = month;
    insert_sale(ledger, rec);
    record(ledger, "ADD", sid, NULL, 0, false);
    return "OK ADD " + sid;
}

std::string do_update(Ledger &ledger, const std::vector<std::string> &tokens) {
    if (arity(tokens) != 3) {
        return "ERR SYNTAX";
    }
    std::string sid;
    if (check_ident(tokens[1], sid) != "OK") {
        return "ERR ARG";
    }
    long long amount = 0;
    int units = 0;
    std::string code = check_amount(tokens[2], AMOUNT_MAX, amount);
    if (code != "OK") {
        return code;
    }
    code = check_units(tokens[3], units);
    if (code != "OK") {
        return code;
    }
    Sale *rec = find_sale(ledger, sid);
    if (rec == NULL) {
        return "ERR NOTFOUND";
    }
    Sale before = *rec;
    rec->amount = amount;
    rec->units = units;
    record(ledger, "UPDATE", sid, &before, 0, false);
    return "OK UPDATE " + sid;
}

std::string do_del(Ledger &ledger, const std::vector<std::string> &tokens) {
    if (arity(tokens) != 1) {
        return "ERR SYNTAX";
    }
    std::string sid;
    if (check_ident(tokens[1], sid) != "OK") {
        return "ERR ARG";
    }
    Sale erased;
    if (!erase_sale(ledger, sid, erased)) {
        return "ERR NOTFOUND";
    }
    record(ledger, "DEL", sid, &erased, 0, false);
    return "OK DEL " + sid;
}

std::string do_goal(Ledger &ledger, const std::vector<std::string> &tokens) {
    if (arity(tokens) != 2) {
        return "ERR SYNTAX";
    }
    std::string rep;
    if (check_ident(tokens[1], rep) != "OK") {
        return "ERR ARG";
    }
    long long target = 0;
    std::string code = check_amount(tokens[2], GOAL_MAX, target);
    if (code != "OK") {
        return code;
    }
    bool had = has_goal(ledger, rep);
    long long previous = 0;
    if (had) {
        get_goal(ledger, rep, previous);
    }
    set_goal(ledger, rep, target);
    record(ledger, "GOAL", rep, NULL, previous, had);
    return "OK GOAL " + rep;
}
