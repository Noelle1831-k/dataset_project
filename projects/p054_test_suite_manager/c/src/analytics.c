#include "app.h"

static int compare_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

long long mean_score(const CaseItem *items, int count) {
    long long total = 0;
    int idx = 0;
    if (count <= 0) {
        return 0;
    }
    for (idx = 0; idx < count; ++idx) {
        total += score_of(&items[idx]);
    }
    return total / (long long)count;
}

int lower_median(const int *values, int count) {
    int scratch[MAX_CASES];
    int idx = 0;
    if (count <= 0) {
        return 0;
    }
    for (idx = 0; idx < count; ++idx) {
        scratch[idx] = values[idx];
    }
    qsort(scratch, (size_t)count, sizeof(int), compare_int);
    return scratch[(count - 1) / 2];
}

int over_budget_count(const Store *st) {
    int count = 0;
    int idx = 0;
    for (idx = 0; idx < st->suite_count; ++idx) {
        long long budget = st->budgets[idx];
        long long used = fold_durations(st, st->suite_ids[idx]);
        if (used > budget) {
            count += 1;
        }
    }
    return count;
}

void cmd_stats(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count) {
    int durations[MAX_CASES];
    long long total_duration = 0;
    int idx = 0;
    (void)hist;
    (void)tokens;
    if (count > 1) {
        printf("ERR ARG\n");
        return;
    }
    for (idx = 0; idx < st->case_count; ++idx) {
        durations[idx] = st->cases[idx].duration;
        total_duration += (long long)st->cases[idx].duration;
    }
    printf("STATS cases=%d suites=%d total_duration=%lld mean_score=%lld p50_duration=%d "
           "over_budget=%d\n",
           st->case_count, st->suite_count, total_duration, mean_score(st->cases, st->case_count),
           lower_median(durations, st->case_count), over_budget_count(st));
}
