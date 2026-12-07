#include "common.h"

static int value_cmp(const void *a, const void *b) {
    int64_t left = *(const int64_t *)a;
    int64_t right = *(const int64_t *)b;
    if (left < right) return -1;
    return left > right ? 1 : 0;
}

static int64_t median_of(const int64_t *values, int n) {
    if (n <= 0) {
        return 0;
    }
    if (n % 2 == 1) {
        return values[n / 2];
    }
    return (values[n / 2 - 1] + values[n / 2]) / 2;
}

static int64_t percentile_of(const int64_t *values, int n, int pct) {
    int index;
    if (n <= 0) {
        return 0;
    }
    index = pct * (n - 1) / 100;
    return values[index];
}

void met_summarize(const Expense rows[], int n, Summary *out) {
    int64_t values[MAX_RECORDS];
    int64_t total = 0;
    int64_t outliers = 0;
    int i;
    memset(out, 0, sizeof(*out));
    for (i = 0; i < n; i += 1) {
        values[i] = rows[i].cents;
    }
    qsort(values, (size_t)n, sizeof(int64_t), value_cmp);
    out->count = (int64_t)n;
    if (n == 0) {
        return;
    }
    for (i = 0; i < n; i += 1) {
        total += values[i];
    }
    out->total = total;
    out->avg = total / (int64_t)n;
    out->threshold = out->avg * 2;
    for (i = 0; i < n; i += 1) {
        if (values[i] > out->threshold) {
            outliers += 1;
        }
    }
    out->outliers = outliers;
    out->median = median_of(values, n);
    out->p90 = percentile_of(values, n, 90);
    out->min = values[0];
    out->max = values[n - 1];
}

void met_print_head(const Scope *scope, const Summary *summary, int64_t spend,
                    int64_t budget, int64_t remaining, int64_t util) {
    char label[CAT_MAX + 12];
    if (scope->has_category) {
        snprintf(label, sizeof(label), "category=%s", scope->category);
    } else {
        snprintf(label, sizeof(label), "all");
    }
    printf("REPORT scope=%s count=%" PRId64 " total=%" PRId64 " avg=%" PRId64
           " median=%" PRId64 " p90=%" PRId64 " max=%" PRId64 " min=%" PRId64 "\n",
           label, summary->count, summary->total, summary->avg, summary->median,
           summary->p90, summary->max, summary->min);
    printf("ROLLUP spend=%" PRId64 " budget=%" PRId64 " remaining=%" PRId64 " util=%" PRId64 "\n",
           spend, budget, remaining, util);
}

void met_print_tail(const Scope *scope, const Summary *summary, int categories,
                    int64_t basis, int64_t projected) {
    printf("FORECAST horizon=%" PRId64 " basis_days=%" PRId64 " projected=%" PRId64 "\n",
           scope->horizon, basis, projected);
    printf("OUTLIERS count=%" PRId64 " threshold=%" PRId64 "\n",
           summary->outliers, summary->threshold);
    printf("END categories=%d\n", categories);
}

void met_print_leaderboard(const RankRow rows[], int nrows, int64_t total, int categories, int k) {
    int i;
    printf("LEADERBOARD k=%d total=%" PRId64 " categories=%d\n", k, total, categories);
    for (i = 0; i < nrows; i += 1) {
        printf("%" PRId64 " name=%s spent=%" PRId64 " share=%" PRId64 "\n",
               rows[i].rank, rows[i].name, rows[i].cents, rows[i].share);
    }
    printf("END\n");
}
