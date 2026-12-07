#include "app.h"

int rank_cmp(const Unit *a, const Unit *b) {
    if (a->power != b->power) {
        return a->power > b->power ? -1 : 1;
    }
    if (a->cost != b->cost) {
        return a->cost < b->cost ? -1 : 1;
    }
    return strcmp(a->uid, b->uid);
}

static int qsort_rank(const void *left, const void *right) {
    const Unit *a = (const Unit *)left;
    const Unit *b = (const Unit *)right;
    return rank_cmp(a, b);
}

long long best_power(const Unit *units, int n) {
    long long best = 0;
    int seen = 0;
    int i = 0;
    while (i < n) {
        if (strcmp(units[i].status, "ACTIVE") == 0) {
            if (!seen) {
                best = units[i].power;
                seen = 1;
            } else if (units[i].power > best) {
                best = units[i].power;
            }
        }
        i += 1;
    }
    return best;
}

void op_top(Store *store, char **args, int n) {
    if (n != 1) {
        printf("ERR ARG\n");
        return;
    }
    long long k = 0;
    if (!parse_int(args[0], &k)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(k, 1, 1000)) {
        printf("ERR RANGE\n");
        return;
    }
    int cap = store->count > 0 ? store->count : 1;
    Unit *rows = (Unit *)malloc(sizeof(Unit) * (size_t)cap);
    if (rows == NULL) {
        printf("EMPTY\n");
        return;
    }
    int total = 0;
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->units[i].status, "ACTIVE") == 0) {
            rows[total] = store->units[i];
            total += 1;
        }
        i += 1;
    }
    qsort(rows, (size_t)total, sizeof(Unit), qsort_rank);
    if (total == 0) {
        printf("EMPTY\n");
    } else {
        long long limit = k;
        if (limit > (long long)total) {
            limit = (long long)total;
        }
        long long pos = 1;
        while (pos <= limit) {
            Unit *unit = &rows[pos - 1];
            printf("RANK %lld %s %lld\n", pos, unit->uid, unit->power);
            pos += 1;
        }
    }
    free(rows);
}
