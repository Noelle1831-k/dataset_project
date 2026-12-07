#include "common.h"

static int compare_duration(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

void met_calculate(Registry *repo, MetricData *out) {
    int total = 0;
    int pending = 0;
    int done = 0;
    int64_t duration = 0;
    reg_counts(repo, &total, &pending, &done, &duration);
    memset(out, 0, sizeof(MetricData));
    out->tasks = total;
    out->pending = pending;
    out->done = done;
    out->total = duration;
    out->alert = "normal";
    int64_t values[TM_MAX_TASKS];
    for (int index = 0; index < repo->count; index += 1) {
        const Task *task = &repo->tasks[index];
        values[index] = task->duration;
        if (task->duration > 120) out->long_tasks += 1;
        if (strcmp(task->status, "pending") == 0) out->load += task->duration;
    }
    qsort(values, (size_t)repo->count, sizeof(values[0]), compare_duration);
    out->mean = total == 0 ? 0 : duration / total;
    if (repo->count > 0) {
        int middle = repo->count / 2;
        out->median = repo->count % 2 ? values[middle]
            : (values[middle - 1] + values[middle]) / 2;
        int rank = (9 * repo->count + 9) / 10;
        out->p90 = values[rank - 1];
    }
    if (out->load > 480) out->alert = "high";
}

StatusCode met_render(MetricData *data, char *out, size_t capacity) {
    int written = snprintf(out, capacity,
        "REPORT tasks=%d pending=%d done=%d total=%" PRId64 " mean=%" PRId64
        " median=%" PRId64 " p90=%" PRId64 " long=%d load=%" PRId64 " alert=%s",
        data->tasks, data->pending, data->done, data->total, data->mean,
        data->median, data->p90, data->long_tasks, data->load, data->alert);
    return written >= 0 && (size_t)written < capacity ? ST_OK : ST_LIMIT;
}
