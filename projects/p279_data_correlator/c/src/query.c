#include "app.h"

void cmd_range(Store *st, char *toks[], int nt) {
    if (nt != 4) {
        printf("%s\n", ERR_SYNTAX);
        return;
    }
    Dataset *d = store_find(st, toks[1]);
    if (d == NULL) {
        printf("%s\n", ERR_NO_DS);
        return;
    }
    int lo = 0;
    int hi = 0;
    if (!parse_coord(toks[2], &lo) || !parse_coord(toks[3], &hi)) {
        printf("%s\n", ERR_ARG);
        return;
    }
    int count = 0;
    long long total = 0;
    int hits[MAX_POINTS];
    int hit_count = 0;
    for (int i = 0; i < d->n; i += 1) {
        int x = d->xs[i];
        if (x < lo || x > hi) {
            continue;
        }
        count += 1;
        total += (long long)d->ys[i];
        hits[hit_count] = i + 1;
        hit_count += 1;
    }
    printf("OK count=%d sy=%lld idx=", count, total);
    if (hit_count == 0) {
        printf("-");
    } else {
        for (int i = 0; i < hit_count; i += 1) {
            if (i > 0) {
                printf(",");
            }
            printf("%d", hits[i]);
        }
    }
    printf("\n");
}

void cmd_list(Store *st, char *toks[], int nt) {
    (void)toks;
    if (nt != 1) {
        printf("%s\n", ERR_SYNTAX);
        return;
    }
    char *ids[MAX_DATASETS];
    int count = store_sorted_ids(st, ids, MAX_DATASETS);
    if (count == 0) {
        printf("OK c=0 -\n");
        return;
    }
    printf("OK c=%d", count);
    for (int i = 0; i < count; i += 1) {
        Dataset *d = store_find(st, ids[i]);
        printf(" %s:%s:%d", d->id, d->name, d->n);
    }
    printf("\n");
}
