#include "app.h"

typedef struct {
    long long score;
    char eid[32];
} RankItem;

static long long score_of(Store *store, const Experience *exp) {
    int idx = category_index(exp->cat);
    long long weight = idx >= 0 ? store->prefs[idx] : 0;
    return ((long long)exp->rating * (10000 + weight)) / 10000;
}

static int cmp_rank(const void *left, const void *right) {
    const RankItem *a = (const RankItem *)left;
    const RankItem *b = (const RankItem *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    return strcmp(a->eid, b->eid);
}

void cmd_recommend(Store *store, History *hist, const Tokens *tokens) {
    (void)hist;
    if (tokens->count != 3) {
        printf("ERR ARGS\n");
        return;
    }
    if (strcmp(tokens->tok[1], "ALL") != 0 &&
        !valid_category(tokens->tok[1])) {
        printf("ERR ARGS\n");
        return;
    }
    long long k = 0;
    if (!parse_int(tokens->tok[2], 1, 50, &k)) {
        printf("ERR ARGS\n");
        return;
    }
    RankItem items[MAX_EXP];
    int n = 0;
    for (int i = 0; i < store->exp_count; i += 1) {
        Experience *exp = &store->exps[i];
        if (!exp->active || exp->seats <= 0) {
            continue;
        }
        if (strcmp(tokens->tok[1], "ALL") != 0 &&
            strcmp(exp->cat, tokens->tok[1]) != 0) {
            continue;
        }
        items[n].score = score_of(store, exp);
        strncpy(items[n].eid, exp->eid, sizeof(items[n].eid) - 1);
        items[n].eid[sizeof(items[n].eid) - 1] = '\0';
        n += 1;
    }
    if (n == 0) {
        printf("ERR EMPTY\n");
        return;
    }
    qsort(items, (size_t)n, sizeof(RankItem), cmp_rank);
    int shown = n;
    if ((int)k < shown) {
        shown = (int)k;
    }
    printf("RCOUNT %d\n", shown);
    for (int i = 0; i < shown; i += 1) {
        printf("RANK %d %s %lld\n", i + 1, items[i].eid, items[i].score);
    }
}
