#include "common.h"

static int compare_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

void met_dashboard(const Registry *registry, const char *owner, Summary *summary) {
    memset(summary, 0, sizeof(*summary));
    strcpy(summary->member, owner);
    int64_t values[MAX_TASKS];
    int value_count = 0;
    for (int64_t index = 0; index < registry->count; index++) {
        const Task *task = &registry->items[index];
        if (strcmp(task->owner, owner) != 0) continue;
        summary->tasks++;
        summary->points += task->points;
        values[value_count++] = task->points;
        if (strcmp(task->status, "DONE") == 0) {
            summary->done++;
            summary->done_points += task->points;
        } else {
            summary->open++;
        }
    }
    qsort(values, (size_t)value_count, sizeof(int64_t), compare_values);
    if (summary->tasks > 0) {
        int64_t median_index = (summary->tasks - 1) / 2;
        int64_t p90_index = (9 * summary->tasks + 9) / 10 - 1;
        summary->median = values[median_index];
        summary->p90 = values[p90_index];
        summary->completion = summary->done * 10000 / summary->tasks;
    }
}

void met_dashboard_line(const Summary *summary, char out[LINE_MAX_LEN]) {
    snprintf(out, LINE_MAX_LEN,
             "MEMBER %s TASKS %" PRId64 " OPEN %" PRId64 " DONE %" PRId64
             " POINTS %" PRId64 " DONE_POINTS %" PRId64 " COMPLETION %" PRId64
             " MEDIAN %" PRId64 " P90 %" PRId64,
             summary->member, summary->tasks, summary->open, summary->done,
             summary->points, summary->done_points, summary->completion,
             summary->median, summary->p90);
}

void met_rank_line(int64_t position, const RankRow *row, char out[LINE_MAX_LEN]) {
    snprintf(out, LINE_MAX_LEN, "RANK %" PRId64 " %s DONE %" PRId64 " POINTS %" PRId64,
             position, row->owner, row->done_count, row->done_points);
}

void met_count_line(int64_t count, char out[LINE_MAX_LEN]) {
    snprintf(out, LINE_MAX_LEN, "COUNT %" PRId64, count);
}
