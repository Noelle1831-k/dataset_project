#include "app.h"

void cmd_set_budget(LedgerStore *eng, const char *cat, int64_t cents) {
    CategoryStat *c = store_get_or_create_cat(eng, cat);
    c->has_budget = true;
    c->budget = cents;
    printf("OK BUDGET %s %" PRId64 "\n", c->category, cents);
}

void cmd_add_expense(LedgerStore *eng, const char *cat, int64_t cents, const char *label) {
    if (eng->exp_len == eng->exp_cap) {
        size_t ncap = eng->exp_cap ? eng->exp_cap * 2 : 32;
        Expense *narr = realloc(eng->expenses, ncap * sizeof(Expense));
        if (!narr) {
            exit(1);
        }
        eng->expenses = narr;
        eng->exp_cap = ncap;
    }
    int64_t eid = eng->next_id;
    eng->next_id += 1;
    Expense *e = &eng->expenses[eng->exp_len];
    eng->exp_len += 1;
    e->id = eid;
    snprintf(e->category, MAX_TOKEN_LEN, "%s", cat);
    e->cents = cents;
    snprintf(e->label, MAX_TOKEN_LEN, "%s", label);
    e->active = true;

    store_apply_delta(eng, cat, cents, 1);
    history_push(eng, true, eid);
    printf("OK ADD %" PRId64 "\n", eid);
    CategoryStat *c = store_get_or_create_cat(eng, cat);
    if (c->has_budget && c->spent > c->budget) {
        printf("ALERT OVER_BUDGET %s %" PRId64 "/%" PRId64 "\n", c->category, c->spent, c->budget);
    }
}

void cmd_delete_expense(LedgerStore *eng, int64_t eid) {
    if (eid < 1 || (size_t)eid > eng->exp_len || !eng->expenses[eid - 1].active) {
        puts("ERR NOT_FOUND");
        return;
    }
    Expense *e = &eng->expenses[eid - 1];
    e->active = false;
    store_apply_delta(eng, e->category, -e->cents, -1);
    history_push(eng, false, eid);
    printf("OK DEL %" PRId64 "\n", eid);
}
