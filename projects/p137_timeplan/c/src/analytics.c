#include "app.h"

Stats build_stats(const Store *store, int now) {
    Stats result = {0, 0, 0, 0, 0, 0, 0, 0};
    int progress_sum = 0;
    int priority_sum = 0;
    int index = 0;
    while (index < store->task_count) {
        const Task *task = &store->tasks[index];
        result.count += 1;
        progress_sum += task->progress;
        priority_sum += task->priority;
        if (task->priority > result.max_priority) {
            result.max_priority = task->priority;
        }
        if (task->done) {
            result.done += 1;
        } else {
            result.open += 1;
            result.load += task->duration;
            if (task->deadline < now) {
                result.overdue += 1;
            }
        }
        index += 1;
    }
    if (result.count > 0) {
        result.avg_progress = progress_sum / result.count;
        result.avg_priority = priority_sum / result.count;
    }
    return result;
}

void stats_rows(const Store *store, int now, Rows *rows) {
    Stats values = build_stats(store, now);
    char buffer[LINE_LEN];
    snprintf(buffer, LINE_LEN, "COUNT %d", values.count);
    rows_add(rows, buffer);
    snprintf(buffer, LINE_LEN, "OPEN %d", values.open);
    rows_add(rows, buffer);
    snprintf(buffer, LINE_LEN, "DONE %d", values.done);
    rows_add(rows, buffer);
    snprintf(buffer, LINE_LEN, "LOAD %d", values.load);
    rows_add(rows, buffer);
    snprintf(buffer, LINE_LEN, "AVGPROG %d", values.avg_progress);
    rows_add(rows, buffer);
    snprintf(buffer, LINE_LEN, "AVGPRI %d", values.avg_priority);
    rows_add(rows, buffer);
    snprintf(buffer, LINE_LEN, "MAXPRI %d", values.max_priority);
    rows_add(rows, buffer);
    snprintf(buffer, LINE_LEN, "OVERDUE %d", values.overdue);
    rows_add(rows, buffer);
}
