#include "app.h"

/* Validation-first state transitions that record undo actions. */

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

void cmd_add(Store *store, Hist *hist, char tokens[][TOKEN_LEN], int count) {
    if (count != 5) {
        fail("SYNTAX");
        return;
    }
    const char *cat = tokens[2];
    if (!valid_cat(cat)) {
        fail("CAT");
        return;
    }
    long long eid = 0;
    const char *code = num_error(tokens[1], MAX_ID, 1, &eid);
    if (code != NULL) {
        fail(code);
        return;
    }
    long long amount = 0;
    code = num_error(tokens[3], MAX_AMOUNT, 0, &amount);
    if (code != NULL) {
        fail(code);
        return;
    }
    long long day = 0;
    code = num_error(tokens[4], MAX_DAY, 1, &day);
    if (code != NULL) {
        fail(code);
        return;
    }
    if (store_find(store, (int)eid) >= 0) {
        fail("DUP");
        return;
    }
    Expense exp;
    exp.eid = (int)eid;
    strcpy(exp.cat, cat);
    exp.amount = amount;
    exp.day = (int)day;
    if (!store_put(store, &exp)) {
        fail("FULL");
        return;
    }
    hist_record_add(hist, exp.eid);
    printf("OK ADD %d\n", exp.eid);
}

void cmd_update(Store *store, Hist *hist, char tokens[][TOKEN_LEN], int count) {
    if (count != 3) {
        fail("SYNTAX");
        return;
    }
    long long eid = 0;
    const char *code = num_error(tokens[1], MAX_ID, 1, &eid);
    if (code != NULL) {
        fail(code);
        return;
    }
    long long amount = 0;
    code = num_error(tokens[2], MAX_AMOUNT, 0, &amount);
    if (code != NULL) {
        fail(code);
        return;
    }
    Expense *exp = store_get(store, (int)eid);
    if (exp == NULL) {
        fail("NOENT");
        return;
    }
    long long previous = exp->amount;
    exp->amount = amount;
    hist_record_update(hist, exp->eid, previous);
    printf("OK UPD %d\n", exp->eid);
}

void cmd_delete(Store *store, Hist *hist, char tokens[][TOKEN_LEN], int count) {
    if (count != 2) {
        fail("SYNTAX");
        return;
    }
    long long eid = 0;
    const char *code = num_error(tokens[1], MAX_ID, 1, &eid);
    if (code != NULL) {
        fail(code);
        return;
    }
    Expense dropped;
    if (!store_drop(store, (int)eid, &dropped)) {
        fail("NOENT");
        return;
    }
    hist_record_delete(hist, &dropped);
    printf("OK DEL %d\n", dropped.eid);
}

void cmd_budget(Store *store, Hist *hist, char tokens[][TOKEN_LEN], int count) {
    if (count != 3) {
        fail("SYNTAX");
        return;
    }
    const char *cat = tokens[1];
    if (!valid_cat(cat)) {
        fail("CAT");
        return;
    }
    long long limit = 0;
    const char *code = num_error(tokens[2], MAX_AMOUNT, 0, &limit);
    if (code != NULL) {
        fail(code);
        return;
    }
    bool had = false;
    long long previous = 0;
    budget_set(store, cat, limit, &had, &previous);
    hist_record_budget(hist, cat, had, previous);
    printf("OK BUDGET %s %lld\n", cat, limit);
}
