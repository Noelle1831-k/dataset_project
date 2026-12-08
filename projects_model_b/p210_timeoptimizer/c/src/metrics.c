#include "common.h"

static int met_compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

static void met_append(char *out, size_t cap, size_t *used, const char *format, ...) {
    va_list args;
    int written;
    if (*used >= cap) {
        return;
    }
    va_start(args, format);
    written = vsnprintf(out + *used, cap - *used, format, args);
    va_end(args);
    if (written < 0) {
        return;
    }
    *used += (size_t)written;
    if (*used >= cap) {
        *used = cap - 1;
        out[*used] = '\0';
    }
}

Stats met_stats(const Registry *reg) {
    Stats stats;
    int values[MAX_TASKS];
    int i;
    memset(&stats, 0, sizeof(stats));
    if (reg->count == 0) {
        return stats;
    }
    for (i = 0; i < reg->count; ++i) {
        values[i] = reg->tasks[i].dur;
        stats.total += reg->tasks[i].dur;
    }
    qsort(values, (size_t)reg->count, sizeof(int), met_compare_ints);
    stats.avg = stats.total / reg->count;
    if (reg->count % 2 == 1) {
        stats.median = values[reg->count / 2];
    } else {
        stats.median = (values[reg->count / 2 - 1] + values[reg->count / 2]) / 2;
    }
    {
        int rank = (9 * reg->count + 9) / 10;
        stats.p90 = values[rank - 1];
    }
    return stats;
}

void met_format_plan(const Plan *plan, char *out, size_t cap) {
    size_t used = 0;
    int i;
    met_append(out, cap, &used, "PLAN count=%d makespan=%" PRId64 " late=%d total_late=%" PRId64 " order=",
               plan->count, plan->makespan, plan->late, plan->total_late);
    if (plan->count == 0) {
        met_append(out, cap, &used, "-");
    }
    for (i = 0; i < plan->count; ++i) {
        if (i > 0) met_append(out, cap, &used, ",");
        met_append(out, cap, &used, "%s", plan->order[i]);
    }
}

void met_format_filter(char ids[MAX_TASKS][MAX_ID + 1], int nids, char *out, size_t cap) {
    size_t used = 0;
    int i;
    met_append(out, cap, &used, "FILTER count=%d ids=", nids);
    if (nids == 0) {
        met_append(out, cap, &used, "-");
    }
    for (i = 0; i < nids; ++i) {
        if (i > 0) met_append(out, cap, &used, ",");
        met_append(out, cap, &used, "%s", ids[i]);
    }
}

void met_report(const Registry *reg, const Plan *plan, int version, char *out, size_t cap) {
    Stats stats = met_stats(reg);
    size_t used = 0;
    int done = 0;
    int i;
    for (i = 0; i < reg->count; ++i) {
        done += reg->tasks[i].done;
    }
    met_append(out, cap, &used,
               "REPORT tasks=%d done=%d pending=%d total=%" PRId64 " avg=%" PRId64
               " median=%" PRId64 " p90=%" PRId64 " late=%d total_late=%" PRId64
               " version=%d",
               reg->count, done, reg->count - done, stats.total, stats.avg, stats.median,
               stats.p90, plan->late, plan->total_late, version);
}
