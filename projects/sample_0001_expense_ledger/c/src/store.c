#include "app.h"

void store_init(LedgerStore *eng) {
    eng->expenses = NULL;
    eng->exp_len = 0;
    eng->exp_cap = 0;
    eng->cats = NULL;
    eng->cat_len = 0;
    eng->cat_cap = 0;
    eng->undo_stack = NULL;
    eng->undo_len = 0;
    eng->undo_cap = 0;
    eng->next_id = 1;
    eng->total_cents = 0;
    eng->active_count = 0;
}

void store_free(LedgerStore *eng) {
    free(eng->expenses);
    free(eng->cats);
    free(eng->undo_stack);
    store_init(eng);
}

CategoryStat *store_get_or_create_cat(LedgerStore *eng, const char *name) {
    for (size_t i = 0; i < eng->cat_len; i++) {
        if (strcmp(eng->cats[i].category, name) == 0) {
            return &eng->cats[i];
        }
    }
    if (eng->cat_len == eng->cat_cap) {
        size_t ncap = eng->cat_cap ? eng->cat_cap * 2 : 16;
        CategoryStat *narr = realloc(eng->cats, ncap * sizeof(CategoryStat));
        if (!narr) {
            exit(1);
        }
        eng->cats = narr;
        eng->cat_cap = ncap;
    }
    CategoryStat *c = &eng->cats[eng->cat_len];
    eng->cat_len += 1;
    snprintf(c->category, MAX_TOKEN_LEN, "%s", name);
    c->spent = 0;
    c->has_budget = false;
    c->budget = 0;
    return c;
}

void store_apply_delta(LedgerStore *eng, const char *cat, int64_t delta, int64_t count_delta) {
    CategoryStat *c = store_get_or_create_cat(eng, cat);
    c->spent += delta;
    eng->total_cents += delta;
    eng->active_count += count_delta;
}
