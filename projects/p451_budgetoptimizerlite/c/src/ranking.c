#include "app.h"

long long score_of(const Entry *e) {
    long long base = e->amount;
    if (strcmp(e->kind, "expense") == 0) {
        base = (long long)e->amount + e->goal;
    }
    return base * 100 + e->prio;
}

static int cmp_rank(const void *a, const void *b) {
    const Entry *ea = (const Entry *)a;
    const Entry *eb = (const Entry *)b;
    long long sa = score_of(ea);
    long long sb = score_of(eb);
    if (sa != sb) {
        if (sa > sb) {
            return -1;
        }
        return 1;
    }
    return strcmp(ea->eid, eb->eid);
}

void cmd_rank(Store *st, const Tokens *t) {
    if (t->count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    char selector[MAX_NAME];
    const char *code = parse_selector_tok(t->tok[1], selector);
    if (code != NULL) {
        printf("ERR %s\n", code);
        return;
    }
    int topn = 0;
    code = parse_count_tok(t->tok[2], 64, &topn);
    if (code != NULL) {
        printf("ERR %s\n", code);
        return;
    }
    Entry sorted[MAX_ENTRIES];
    int total = store_sorted(st, sorted, MAX_ENTRIES);
    Entry pool[MAX_ENTRIES];
    int n = 0;
    int i = 0;
    while (i < total) {
        if (strcmp(selector, "ALL") == 0 || strcmp(sorted[i].kind, selector) == 0) {
            entry_copy(&pool[n], &sorted[i]);
            n += 1;
        }
        i += 1;
    }
    qsort(pool, (size_t)n, sizeof(Entry), cmp_rank);
    int shown = n;
    if (shown > topn) {
        shown = topn;
    }
    i = 0;
    while (i < shown) {
        printf("RANK %d %s %s %d %s %d %d %lld\n",
               i + 1, pool[i].eid, pool[i].kind, pool[i].amount,
               pool[i].cat, pool[i].goal, pool[i].prio, score_of(&pool[i]));
        i += 1;
    }
    printf("RANKED %d %d\n", shown, total);
}
