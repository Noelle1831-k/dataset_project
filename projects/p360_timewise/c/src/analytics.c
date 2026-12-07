#include "app.h"

int median_duration(const Task *tasks, int count) {
    if (count == 0) {
        return 0;
    }
    int values[MAX_TASKS];
    for (int index = 0; index < count; index++) {
        values[index] = tasks[index].duration;
    }
    for (int outer = 1; outer < count; outer++) {
        int key = values[outer];
        int inner = outer - 1;
        while (inner >= 0 && values[inner] > key) {
            values[inner + 1] = values[inner];
            inner--;
        }
        values[inner + 1] = key;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    int total = values[middle - 1] + values[middle];
    return total / 2;
}

Stats compute_stats(Store *db) {
    Stats stats;
    Task tasks[MAX_TASKS];
    int count = 0;
    int ids[MAX_TASKS];
    int total = sort_ids(db, ids);
    for (int index = 0; index < total; index++) {
        Task *task = find_task(db, ids[index]);
        if (task == NULL) {
            continue;
        }
        tasks[count] = *task;
        count += 1;
    }
    stats.total = count;
    stats.todo = 0;
    stats.done = 0;
    stats.duration_sum = 0;
    stats.avg_priority = 0;
    stats.median_duration = 0;
    stats.min_deadline = -1;
    for (int index = 0; index < count; index++) {
        Task *task = &tasks[index];
        if (task->done) {
            stats.done += 1;
        } else {
            stats.todo += 1;
        }
        stats.duration_sum += task->duration;
        stats.avg_priority += task->priority;
        if (stats.min_deadline < 0 || task->deadline < stats.min_deadline) {
            stats.min_deadline = task->deadline;
        }
    }
    if (stats.total > 0) {
        stats.avg_priority = stats.avg_priority / stats.total;
    }
    stats.median_duration = median_duration(tasks, count);
    return stats;
}

void handle_stats(Store *db) {
    Stats stats = compute_stats(db);
    printf("STATS %d %d %d %d %d %d %d\n", stats.total, stats.todo, stats.done, stats.duration_sum,
           stats.avg_priority, stats.median_duration, stats.min_deadline);
}
