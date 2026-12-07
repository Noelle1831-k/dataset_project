#include "app.h"

typedef struct {
    char id[MAX_NAME + 1];
    int value;
} RankRow;

static int cmp_rank(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    int av = a->value < 0 ? -a->value : a->value;
    int bv = b->value < 0 ? -b->value : b->value;
    if (av != bv) {
        return bv - av;
    }
    return strcmp(a->id, b->id);
}

void cmd_top(Store *st, char *toks[], int nt) {
    if (nt != 2) {
        printf("%s\n", ERR_SYNTAX);
        return;
    }
    int limit = 0;
    if (!parse_positive(toks[1], 1, MAX_DATASETS, &limit)) {
        printf("%s\n", ERR_ARG);
        return;
    }
    RankRow rows[MAX_DATASETS];
    int count = 0;
    char *ids[MAX_DATASETS];
    int total = store_sorted_ids(st, ids, MAX_DATASETS);
    for (int i = 0; i < total; i += 1) {
        Dataset *d = store_find(st, ids[i]);
        if (d == NULL || d->n < 2) {
            continue;
        }
        int value = 0;
        if (!pearson_bps(d, &value)) {
            continue;
        }
        strncpy(rows[count].id, d->id, MAX_NAME);
        rows[count].id[MAX_NAME] = '\0';
        rows[count].value = value;
        count += 1;
    }
    if (count == 0) {
        printf("OK c=0 -\n");
        return;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), cmp_rank);
    int picked = count < limit ? count : limit;
    printf("OK c=%d", picked);
    for (int i = 0; i < picked; i += 1) {
        printf(" %s:%d", rows[i].id, rows[i].value);
    }
    printf("\n");
}
