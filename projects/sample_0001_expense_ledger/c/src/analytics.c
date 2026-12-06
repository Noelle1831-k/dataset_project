#include "app.h"

static int cmp_int64_asc(const void *a, const void *b) {
    int64_t va = *(const int64_t *)a;
    int64_t vb = *(const int64_t *)b;
    if (va < vb) {
        return -1;
    }
    if (va > vb) {
        return 1;
    }
    return 0;
}

static int64_t count_outliers_arr(int64_t *vals, int n, int64_t threshold) {
    int64_t outliers = 0;
    int idx = 0;
    while (idx < n) {
        if (vals[idx] > threshold) {
            outliers += 1;
        }
        idx += 1;
    }
    return outliers;
}

void cmd_summary(LedgerStore *eng) {
    printf("TOTAL %" PRId64 " COUNT %" PRId64 "\n", eng->total_cents, eng->active_count);
    if (eng->cat_len > 0) {
        CategoryStat **ptrs = malloc(eng->cat_len * sizeof(CategoryStat *));
        size_t cnt = 0;
        for (size_t i = 0; i < eng->cat_len; i++) {
            if (eng->cats[i].spent > 0) {
                ptrs[cnt] = &eng->cats[i];
                cnt += 1;
            }
        }
        qsort(ptrs, cnt, sizeof(CategoryStat *), cmp_cat_name);
        for (size_t i = 0; i < cnt; i++) {
            if (ptrs[i]->has_budget) {
                printf("CAT %s %" PRId64 " %" PRId64 "\n", ptrs[i]->category, ptrs[i]->spent, ptrs[i]->budget);
            } else {
                printf("CAT %s %" PRId64 " NONE\n", ptrs[i]->category, ptrs[i]->spent);
            }
        }
        free(ptrs);
    }
}

void cmd_stats(const LedgerStore *eng) {
    if (eng->exp_len == 0) {
        puts("EMPTY");
        return;
    }
    int64_t *vals = malloc(eng->exp_len * sizeof(int64_t));
    if (!vals) {
        exit(1);
    }
    int n = 0;
    int64_t total = 0;
    for (size_t i = 0; i < eng->exp_len; i++) {
        if (eng->expenses[i].active) {
            vals[n] = eng->expenses[i].cents;
            total += eng->expenses[i].cents;
            n += 1;
        }
    }
    if (n == 0) {
        free(vals);
        puts("EMPTY");
        return;
    }
    qsort(vals, (size_t)n, sizeof(int64_t), cmp_int64_asc);
    int64_t mean = total / n;
    int mid = n / 2;
    int64_t median = (n % 2 == 1) ? vals[mid] : ((vals[mid - 1] + vals[mid]) / 2);
    int64_t threshold = mean * 2;
    int64_t outliers = count_outliers_arr(vals, n, threshold);
    free(vals);
    printf("STATS %d %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64 "\n", n, total, mean, median, outliers);
}
