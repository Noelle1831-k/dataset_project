#include "common.h"

static int met_cmp_asc(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int64_t met_mean(const int64_t *values, int n) {
    if (n <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int index = 0; index < n; index += 1) {
        total += values[index];
    }
    return dom_trunc_div(total, n);
}

int64_t met_median(const int64_t *values, int n) {
    if (n <= 0) {
        return 0;
    }
    return values[(n - 1) / 2];
}

int64_t met_percentile(const int64_t *values, int n, int pct) {
    if (n <= 0) {
        return 0;
    }
    int64_t rank = ((int64_t)pct * n + 99) / 100;
    if (rank < 1) {
        rank = 1;
    }
    return values[(int)(rank - 1)];
}

int64_t met_deviation(const int64_t *values, int n, int64_t center) {
    if (n <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int index = 0; index < n; index += 1) {
        total += llabs(values[index] - center);
    }
    return dom_trunc_div(total, n);
}

int64_t met_outliers(const int64_t *values, int n, int64_t center, int64_t spread) {
    if (n <= 0 || spread == 0) {
        return 0;
    }
    int64_t count = 0;
    for (int index = 0; index < n; index += 1) {
        if (llabs(values[index] - center) >= 2 * spread) {
            count += 1;
        }
    }
    return count;
}

void met_report(const Registry *reg, const char *kind) {
    int live = reg_count_status(reg, STATUS_ACTIVE);
    Record *pool = live > 0 ? (Record *)malloc(sizeof(Record) * (size_t)live) : NULL;
    int64_t *values = live > 0 ? (int64_t *)malloc(sizeof(int64_t) * (size_t)live) : NULL;
    int count = 0;
    if (pool != NULL) {
        int stored = reg_collect(reg, pool, live, true);
        for (int index = 0; index < stored; index += 1) {
            if (strcmp(kind, SCOPE_ALL) == 0 || strcmp(pool[index].kind, kind) == 0) {
                values[count] = pool[index].value;
                count += 1;
            }
        }
    }
    if (values != NULL) {
        qsort(values, (size_t)count, sizeof(int64_t), met_cmp_asc);
    }
    int64_t sum = 0;
    for (int index = 0; index < count; index += 1) {
        sum += values[index];
    }
    int64_t center = met_mean(values, count);
    int64_t spread = met_deviation(values, count, center);
    int archived = reg_count_status(reg, STATUS_ARCHIVED);
    printf("REPORT %s count=%d sum=%" PRId64 " min=%" PRId64 " max=%" PRId64
           " mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64 " mad=%" PRId64
           " outliers=%" PRId64 "\n",
           kind, count, sum, count > 0 ? values[0] : 0, count > 0 ? values[count - 1] : 0,
           center, met_median(values, count), met_percentile(values, count, 90), spread,
           met_outliers(values, count, center, spread));
    printf("INVENTORY live=%d archived=%d issued=%" PRId64 " total=%" PRId64 "\n", live, archived,
           reg->issued, srch_kind_total(reg, kind));
    free(values);
    free(pool);
}

void met_inspect(Registry *reg, int64_t rid) {
    Record *record = reg_get(reg, rid);
    if (record == NULL) {
        out_err("NOT_FOUND");
        return;
    }
    printf("INSPECT %" PRId64 " %s %s %" PRId64 " %s %" PRId64 " %" PRId64 "\n", record->rid,
           record->name, record->kind, record->value, record->status, record->ops, record->rev);
}
