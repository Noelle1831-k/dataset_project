#include "common.h"

static int rank_compare(const void *left, const void *right) {
    const Roll *first = (const Roll *)left;
    const Roll *second = (const Roll *)right;
    if (first->score != second->score) {
        return first->score > second->score ? -1 : 1;
    }
    if (first->sum != second->sum) {
        return first->sum > second->sum ? -1 : 1;
    }
    if (first->id < second->id) {
        return -1;
    }
    if (first->id > second->id) {
        return 1;
    }
    return 0;
}

bool srch_filter_by_sum(const Roll *records, int n, int64_t low, int64_t high,
                        Roll *out, int *out_n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (records[i].sum >= low && records[i].sum <= high) {
            out[count] = records[i];
            count += 1;
        }
    }
    *out_n = count;
    return count > 0;
}

void srch_sort(Roll *records, int n) {
    qsort(records, (size_t)n, sizeof(Roll), rank_compare);
}

void srch_print_leaderboard(Roll *records, int n, int64_t k) {
    int limit = 0;
    srch_sort(records, n);
    limit = (int)k < n ? (int)k : n;
    for (int i = 0; i < limit; i++) {
        printf("RANK %d ID=%" PRId64 " SCORE=%" PRId64 " SUM=%" PRId64 "\n",
               i + 1, records[i].id, records[i].score, records[i].sum);
    }
}

void srch_extremes(const Roll *records, int n, int64_t *best, int64_t *worst) {
    *best = records[0].sum;
    *worst = records[0].sum;
    for (int i = 1; i < n; i++) {
        if (records[i].sum > *best) {
            *best = records[i].sum;
        }
        if (records[i].sum < *worst) {
            *worst = records[i].sum;
        }
    }
}
