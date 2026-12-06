#include "app.h"

static int rank_cmp(const void *pa, const void *pb) {
    const RankRow *a = (const RankRow *)pa;
    const RankRow *b = (const RankRow *)pb;
    if (a->impact != b->impact) {
        return a->impact < b->impact ? 1 : -1;
    }
    if (a->lines != b->lines) {
        return a->lines < b->lines ? 1 : -1;
    }
    return strcmp(a->id, b->id);
}

static size_t rank_build(const Store *st, RankRow *rows) {
    size_t n = st->count;
    size_t i;
    int *hits = NULL;
    if (n > 0) {
        hits = (int *)malloc(n * sizeof(int));
    }
    for (i = 0; i < n; i += 1) {
        rows[i].id = st->mods[i].id;
        rows[i].lines = st->mods[i].lines;
        rows[i].impact = 0;
        if (hits != NULL) {
            rows[i].impact = (long long)q_impact(st, (int)i, hits, n);
        }
    }
    free(hits);
    if (n > 1) {
        qsort(rows, n, sizeof(RankRow), rank_cmp);
    }
    return n;
}

void ranking_print(const Store *st, long long k) {
    size_t n = st->count;
    RankRow *rows = NULL;
    size_t i;
    if (n > 0) {
        rows = (RankRow *)malloc(n * sizeof(RankRow));
        if (rows == NULL) {
            printf("TOP 0\n");
            return;
        }
        rank_build(st, rows);
    }
    size_t shown = n;
    if (k >= 0 && (size_t)k < shown) {
        shown = (size_t)k;
    }
    printf("TOP %zu\n", shown);
    for (i = 0; i < shown; i += 1) {
        printf("%zu %s %lld %lld\n", i + 1, rows[i].id, rows[i].impact, rows[i].lines);
    }
    free(rows);
}
