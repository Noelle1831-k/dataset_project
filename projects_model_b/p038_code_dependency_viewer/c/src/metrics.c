#include "common.h"

int64_t met_mean_x100(const int *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int index = 0; index < count; index++) {
        total += (int64_t)values[index];
    }
    return (total * 100) / (int64_t)count;
}

static int cmp_int(const void *left, const void *right) {
    int first = *(const int *)left;
    int second = *(const int *)right;
    return (first > second) - (first < second);
}

int64_t met_median_x100(int *values, int count) {
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int), cmp_int);
    int middle = count / 2;
    if (count % 2 == 1) {
        return (int64_t)values[middle] * 100;
    }
    return ((int64_t)values[middle - 1] + (int64_t)values[middle]) * 50;
}

void met_format_x100(int64_t value, char *out, size_t cap, CliError *err) {
    if (value < 0) {
        lex_fail(err, "RANGE", "metric<0");
        snprintf(out, cap, "0.00");
        return;
    }
    snprintf(out, cap, "%" PRId64 ".%02" PRId64, value / 100, value % 100);
}

void met_summary(int total, int shown, const int *values, int count,
                 char *out, size_t cap) {
    char mean[32];
    char median[32];
    CliError ignored;
    met_format_x100(met_mean_x100(values, count), mean, sizeof(mean), &ignored);
    met_format_x100(met_median_x100((int *)values, count), median,
                    sizeof(median), &ignored);
    snprintf(out, cap, "OK FILTER total=%d shown=%d mean=%s median=%s",
             total, shown, mean, median);
}
