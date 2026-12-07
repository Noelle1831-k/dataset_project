#include "common.h"

static int cmp_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

static int64_t *sorted_copy(const int64_t *values, int count) {
    int64_t *copy = (int64_t *)malloc(sizeof(int64_t) * (size_t)(count > 0 ? count : 1));
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, values, sizeof(int64_t) * (size_t)count);
    qsort(copy, (size_t)count, sizeof(int64_t), cmp_i64);
    return copy;
}

int64_t met_mean(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int index = 0; index < count; ++index) {
        total += values[index];
    }
    return total / (int64_t)count;
}

int64_t met_median(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t *ordered = sorted_copy(values, count);
    if (ordered == NULL) {
        return 0;
    }
    int mid = count / 2;
    int64_t result = (count % 2 == 1) ? ordered[mid] : (ordered[mid - 1] + ordered[mid]) / 2;
    free(ordered);
    return result;
}

int64_t met_percentile(const int64_t *values, int count, int pct) {
    if (count <= 0) {
        return 0;
    }
    int64_t *ordered = sorted_copy(values, count);
    if (ordered == NULL) {
        return 0;
    }
    int64_t rank = ((int64_t)pct * (int64_t)count + 99) / 100 - 1;
    if (rank < 0) {
        rank = 0;
    }
    if (rank >= (int64_t)count) {
        rank = (int64_t)count - 1;
    }
    int64_t result = ordered[rank];
    free(ordered);
    return result;
}

int64_t met_average_score(const TestCase *cases, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int index = 0; index < count; ++index) {
        total += dom_score(&cases[index]);
    }
    return total / (int64_t)count;
}

void met_format_summary(char *buf, size_t cap, const char *suite,
                        const TestCase *cases, int count) {
    int counts[STAT_COUNT] = {0};
    for (int index = 0; index < count; ++index) {
        counts[cases[index].status] += 1;
    }
    snprintf(buf, cap,
             "SUMMARY suite=%s taken=%d pass=%d fail=%d skip=%d block=%d pending=%d score=%" PRId64,
             suite, count, counts[STAT_PASS], counts[STAT_FAIL], counts[STAT_SKIP],
             counts[STAT_BLOCK], counts[STAT_PENDING], met_average_score(cases, count));
}

void met_format_report(char *buf, size_t cap, const Registry *reg,
                       const SuiteRow *rows, int row_count) {
    int counts[STAT_COUNT] = {0};
    int total = reg_total(reg);
    TestCase *cases = (TestCase *)malloc(sizeof(TestCase) * (size_t)(total > 0 ? total : 1));
    int64_t *durations = (int64_t *)malloc(sizeof(int64_t) * (size_t)(total > 0 ? total : 1));
    if (cases == NULL || durations == NULL) {
        free(cases);
        free(durations);
        snprintf(buf, cap, "ERR SYNTAX");
        return;
    }
    int used = reg_all_cases(reg, cases, total);
    reg_status_counts(reg, counts);
    int64_t total_score = 0;
    for (int index = 0; index < used; ++index) {
        durations[index] = cases[index].duration_ms;
        total_score += dom_score(&cases[index]);
    }
    size_t written = (size_t)snprintf(
        buf, cap,
        "REPORT cases=%d suites=%d pass=%d fail=%d skip=%d block=%d pending=%d "
        "mean=%" PRId64 " median=%" PRId64 " p95=%" PRId64 " score=%" PRId64,
        total, row_count, counts[STAT_PASS], counts[STAT_FAIL], counts[STAT_SKIP],
        counts[STAT_BLOCK], counts[STAT_PENDING], met_mean(durations, used),
        met_median(durations, used), met_percentile(durations, used, 95),
        used > 0 ? total_score / (int64_t)used : 0);
    int limit = row_count < 5 ? row_count : 5;
    for (int index = 0; index < limit && written < cap; ++index) {
        written += (size_t)snprintf(buf + written, cap - written,
                                    "\nSUITE %s cases=%d score=%" PRId64,
                                    rows[index].name, rows[index].count, rows[index].score);
    }
    free(cases);
    free(durations);
}
