#include "app.h"

static char response[TOKEN_MAX * 2];

const char *do_add(Ledger *ledger, char tokens[][TOKEN_MAX], int count) {
    if (arity(count) != 6) {
        return "ERR SYNTAX";
    }
    char sid[IDENT_MAX + 1];
    char rep[IDENT_MAX + 1];
    char region[IDENT_MAX + 1];
    long long amount = 0;
    int units = 0;
    int month = 0;
    const char *code = check_ident(tokens[1], sid);
    if (code[0] != 'O') {
        return code;
    }
    code = check_ident(tokens[2], rep);
    if (code[0] != 'O') {
        return code;
    }
    code = check_ident(tokens[3], region);
    if (code[0] != 'O') {
        return code;
    }
    code = check_amount(tokens[4], AMOUNT_MAX, &amount);
    if (code[0] != 'O') {
        return code;
    }
    code = check_units(tokens[5], &units);
    if (code[0] != 'O') {
        return code;
    }
    code = check_month(tokens[6], false, &month);
    if (code[0] != 'O') {
        return code;
    }
    if (find_sale(ledger, sid) >= 0) {
        return "ERR DUP";
    }
    if (ledger->sale_count >= MAX_SALES) {
        return "ERR FULL";
    }
    Sale rec;
    snprintf(rec.id, IDENT_MAX + 1, "%s", sid);
    snprintf(rec.rep, IDENT_MAX + 1, "%s", rep);
    snprintf(rec.region, IDENT_MAX + 1, "%s", region);
    rec.amount = amount;
    rec.units = units;
    rec.month = month;
    insert_sale(ledger, &rec);
    record_action(ledger, "ADD", sid, NULL, 0, false);
    snprintf(response, sizeof(response), "OK ADD %s", sid);
    return response;
}

const char *do_update(Ledger *ledger, char tokens[][TOKEN_MAX], int count) {
    if (arity(count) != 3) {
        return "ERR SYNTAX";
    }
    char sid[IDENT_MAX + 1];
    long long amount = 0;
    int units = 0;
    const char *code = check_ident(tokens[1], sid);
    if (code[0] != 'O') {
        return code;
    }
    code = check_amount(tokens[2], AMOUNT_MAX, &amount);
    if (code[0] != 'O') {
        return code;
    }
    code = check_units(tokens[3], &units);
    if (code[0] != 'O') {
        return code;
    }
    int pos = find_sale(ledger, sid);
    if (pos < 0) {
        return "ERR NOTFOUND";
    }
    Sale before = ledger->sales[pos];
    ledger->sales[pos].amount = amount;
    ledger->sales[pos].units = units;
    record_action(ledger, "UPDATE", sid, &before, 0, false);
    snprintf(response, sizeof(response), "OK UPDATE %s", sid);
    return response;
}

const char *do_del(Ledger *ledger, char tokens[][TOKEN_MAX], int count) {
    if (arity(count) != 1) {
        return "ERR SYNTAX";
    }
    char sid[IDENT_MAX + 1];
    const char *code = check_ident(tokens[1], sid);
    if (code[0] != 'O') {
        return code;
    }
    Sale erased;
    if (!erase_sale(ledger, sid, &erased)) {
        return "ERR NOTFOUND";
    }
    record_action(ledger, "DEL", sid, &erased, 0, false);
    snprintf(response, sizeof(response), "OK DEL %s", sid);
    return response;
}

const char *do_goal(Ledger *ledger, char tokens[][TOKEN_MAX], int count) {
    if (arity(count) != 2) {
        return "ERR SYNTAX";
    }
    char rep[IDENT_MAX + 1];
    long long target = 0;
    const char *code = check_ident(tokens[1], rep);
    if (code[0] != 'O') {
        return code;
    }
    code = check_amount(tokens[2], GOAL_MAX, &target);
    if (code[0] != 'O') {
        return code;
    }
    bool had = has_goal(ledger, rep);
    long long previous = 0;
    if (had) {
        get_goal(ledger, rep, &previous);
    }
    set_goal(ledger, rep, target);
    record_action(ledger, "GOAL", rep, NULL, previous, had);
    snprintf(response, sizeof(response), "OK GOAL %s", rep);
    return response;
}
