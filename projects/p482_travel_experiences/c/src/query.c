#include "app.h"

static int cmp_find(const void *left, const void *right) {
    Experience *a = *(Experience **)left;
    Experience *b = *(Experience **)right;
    if (a->rating != b->rating) {
        return a->rating > b->rating ? -1 : 1;
    }
    if (a->cost != b->cost) {
        return a->cost < b->cost ? -1 : 1;
    }
    return strcmp(a->eid, b->eid);
}

void cmd_find(Store *store, History *hist, const Tokens *tokens) {
    (void)hist;
    if (tokens->count != 5) {
        printf("ERR ARGS\n");
        return;
    }
    if (strcmp(tokens->tok[1], "ALL") != 0 &&
        !valid_category(tokens->tok[1])) {
        printf("ERR ARGS\n");
        return;
    }
    long long max_cost = 0;
    long long min_rating = 0;
    long long limit = 0;
    if (!parse_int(tokens->tok[2], 0, 100000000, &max_cost) ||
        !parse_int(tokens->tok[3], 0, 10000, &min_rating) ||
        !parse_int(tokens->tok[4], 0, 50, &limit)) {
        printf("ERR ARGS\n");
        return;
    }
    Experience *hits[MAX_EXP];
    int n = 0;
    for (int i = 0; i < store->exp_count; i += 1) {
        Experience *exp = &store->exps[i];
        if (!exp->active) {
            continue;
        }
        if (strcmp(tokens->tok[1], "ALL") != 0 &&
            strcmp(exp->cat, tokens->tok[1]) != 0) {
            continue;
        }
        if (exp->cost > max_cost || exp->rating < min_rating) {
            continue;
        }
        hits[n] = exp;
        n += 1;
    }
    qsort(hits, (size_t)n, sizeof(Experience *), cmp_find);
    int shown = n;
    if ((int)limit < shown) {
        shown = (int)limit;
    }
    printf("COUNT %d\n", shown);
    for (int i = 0; i < shown; i += 1) {
        printf("EXP %s %s %s %s %lld %lld %d %d\n",
               hits[i]->eid, hits[i]->name, hits[i]->cat, hits[i]->loc,
               hits[i]->dur, hits[i]->cost, hits[i]->rating, hits[i]->seats);
    }
}
