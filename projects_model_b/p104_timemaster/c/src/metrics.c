#include "common.h"

static int met_compare_i64(const void *left, const void *right) {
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

int64_t met_lower_median(const int64_t *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    int64_t *ordered = (int64_t *)malloc(count * sizeof(int64_t));
    if (ordered == NULL) {
        return 0;
    }
    for (size_t index = 0; index < count; index++) {
        ordered[index] = values[index];
    }
    qsort(ordered, count, sizeof(int64_t), met_compare_i64);
    size_t mid = count / 2;
    int64_t result = ordered[mid];
    if (count % 2 == 0) {
        result = (ordered[mid - 1] + ordered[mid]) / 2;
    }
    free(ordered);
    return result;
}

int64_t met_nearest_rank(const int64_t *values, size_t count, int64_t pct) {
    if (count == 0) {
        return 0;
    }
    int64_t *ordered = (int64_t *)malloc(count * sizeof(int64_t));
    if (ordered == NULL) {
        return 0;
    }
    for (size_t index = 0; index < count; index++) {
        ordered[index] = values[index];
    }
    qsort(ordered, count, sizeof(int64_t), met_compare_i64);
    int64_t size = (int64_t)count;
    int64_t rank = (pct * size + 99) / 100;
    int64_t index = rank - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= size) {
        index = size - 1;
    }
    int64_t result = ordered[index];
    free(ordered);
    return result;
}

ReportStats met_build_report(Task *const *items, size_t count, const char *scope, int64_t day_count) {
    ReportStats stats;
    memset(&stats, 0, sizeof(stats));
    stats.scope = scope;
    stats.count = (int64_t)count;
    int64_t *durations = NULL;
    if (count > 0) {
        durations = (int64_t *)malloc(count * sizeof(int64_t));
    }
    int64_t done_minutes = 0;
    for (size_t index = 0; index < count; index++) {
        const Task *task = items[index];
        stats.minutes += task->dur;
        if (durations != NULL) {
            durations[index] = task->dur;
        }
        if (task->state == ST_DONE) {
            stats.done++;
            done_minutes += task->dur;
        } else if (task->state == ST_PENDING) {
            stats.pending++;
        } else {
            stats.skipped++;
        }
    }
    int64_t capacity = day_count > 0 ? CAPACITY_PER_DAY * day_count : CAPACITY_PER_DAY;
    stats.util = stats.count > 0 ? (done_minutes * 10000) / capacity : 0;
    stats.eff = stats.count > 0 ? (stats.done * 10000) / stats.count : 0;
    stats.median = met_lower_median(durations, count);
    stats.p90 = met_nearest_rank(durations, count, 90);
    free(durations);
    return stats;
}

void met_print_report(const ReportStats *stats) {
    printf("OK REPORT scope=%s count=%" PRId64 " minutes=%" PRId64 " done=%" PRId64
           " pending=%" PRId64 " skipped=%" PRId64 " util=%" PRId64 " median=%" PRId64
           " p90=%" PRId64 " eff=%" PRId64 "\n",
           stats->scope, stats->count, stats->minutes, stats->done, stats->pending,
           stats->skipped, stats->util, stats->median, stats->p90, stats->eff);
}
