#include "common.h"

void met_render_task(const Task *task, char *out, size_t out_size) {
    snprintf(out, out_size,
             "TASK id=%s title=%s priority=%" PRId64 " duration=%" PRId64
             " start=%" PRId64 " end=%" PRId64 " progress=%" PRId64
             " status=%s",
             task->id, task->title, task->priority, task->duration, task->start,
             dom_end(task), task->progress, dom_status(task));
}

void met_render_rank(int64_t position, const Task *task, char *out,
                     size_t out_size) {
    snprintf(out, out_size,
             "RANK rank=%" PRId64 " id=%s score=%" PRId64
             " progress=%" PRId64 " status=%s",
             position, task->id, dom_score(task), task->progress,
             dom_status(task));
}

static void sort_numbers(int64_t *values, size_t count) {
    size_t index;
    for (index = 1; index < count; ++index) {
        int64_t key = values[index];
        size_t cursor = index;
        while (cursor > 0 && key < values[cursor - 1]) {
            values[cursor] = values[cursor - 1];
            cursor--;
        }
        values[cursor] = key;
    }
}

void met_render_report(Registry *registry, char *out, size_t out_size) {
    size_t count = reg_count(registry);
    int64_t pending = 0;
    int64_t active = 0;
    int64_t done = 0;
    int64_t total_minutes = 0;
    int64_t progress_total = 0;
    int64_t avg_progress = 0;
    int64_t median_duration = 0;
    int64_t p90_start = 0;
    int64_t outliers = 0;
    int64_t utilization = 0;
    size_t index;
    int64_t *durations = NULL;
    int64_t *starts = NULL;
    if (count > 0) {
        durations = (int64_t *)malloc(count * sizeof(int64_t));
        starts = (int64_t *)malloc(count * sizeof(int64_t));
        for (index = 0; index < count; ++index) {
            Task *task = reg_at(registry, index);
            const char *status = dom_status(task);
            if (strcmp(status, "PENDING") == 0) {
                pending++;
            } else if (strcmp(status, "ACTIVE") == 0) {
                active++;
            } else {
                done++;
            }
            total_minutes += task->duration;
            progress_total += task->progress;
            if (durations != NULL) durations[index] = task->duration;
            if (starts != NULL) starts[index] = task->start;
        }
        if (durations != NULL && starts != NULL) {
            avg_progress = progress_total / (int64_t)count;
            sort_numbers(durations, count);
            median_duration = durations[(count - 1) / 2];
            sort_numbers(starts, count);
            {
                int64_t p90_index = (9 * (int64_t)count + 9) / 10 - 1;
                if (p90_index < 0) {
                    p90_index = 0;
                }
                p90_start = starts[(size_t)p90_index];
            }
            {
                int64_t mean_duration = total_minutes / (int64_t)count;
                for (index = 0; index < count; ++index) {
                    Task *task = reg_at(registry, index);
                    if (task->duration > 2 * mean_duration) {
                        outliers++;
                    }
                }
            }
            utilization = total_minutes * 10000 / MAX_MINUTE;
        }
        free(durations);
        free(starts);
    }
    snprintf(out, out_size,
             "OK REPORT tasks=%zu pending=%" PRId64 " active=%" PRId64
             " done=%" PRId64 " total_minutes=%" PRId64
             " avg_progress=%" PRId64 " median_duration=%" PRId64
             " p90_start=%" PRId64 " outliers=%" PRId64
             " utilization_bps=%" PRId64,
             count, pending, active, done, total_minutes, avg_progress,
             median_duration, p90_start, outliers, utilization);
}
