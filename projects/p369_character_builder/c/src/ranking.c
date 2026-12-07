#include "app.h"

int rank_less(const Character *a, const Character *b) {
    long long sa = char_score(a);
    long long sb = char_score(b);
    if (sa != sb) {
        return sa > sb;
    }
    if (a->level != b->level) {
        return a->level > b->level;
    }
    return strcmp(a->cid, b->cid) < 0;
}

static int rank_cmp(const void *lhs, const void *rhs) {
    const Character *a = *(const Character *const *)lhs;
    const Character *b = *(const Character *const *)rhs;
    if (rank_less(a, b)) {
        return -1;
    }
    if (rank_less(b, a)) {
        return 1;
    }
    return 0;
}

void cmd_top(Store *store, char tokens[MAX_TOKENS][TOKEN_LEN], int ntokens) {
    Character **pool = NULL;
    long long k = 0;
    int limit = 0;
    int i = 0;
    if (ntokens != 2 || !is_int_tok(tokens[1])) {
        printf("ERR ARGS\n");
        return;
    }
    k = to_int_tok(tokens[1]);
    if (!in_range_ll(k, 1, 100)) {
        printf("ERR RANGE\n");
        return;
    }
    if (store->count == 0) {
        printf("TOP 0\n");
        return;
    }
    pool = (Character **)malloc((size_t)store->count * sizeof(Character *));
    if (pool == NULL) {
        printf("ERR ARGS\n");
        return;
    }
    for (i = 0; i < store->count; i += 1) {
        pool[i] = store->items[i];
    }
    qsort(pool, (size_t)store->count, sizeof(Character *), rank_cmp);
    limit = (int)k;
    if (limit > store->count) {
        limit = store->count;
    }
    printf("TOP %d\n", limit);
    for (i = 0; i < limit; i += 1) {
        printf("TRANK %d %s %lld\n", i + 1, pool[i]->cid, char_score(pool[i]));
    }
    free(pool);
}
