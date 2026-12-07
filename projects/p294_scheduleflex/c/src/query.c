#include "app.h"

static int compare_start(const void *left, const void *right) {
    Task *a = ((Task **)left)[0];
    Task *b = ((Task **)right)[0];
    if (a->start != b->start) {
        return a->start < b->start ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int by_start(Store *st, Task *rows[], int max_rows) {
    int count = 0;
    for (int i = 0; i < st->task_count; i += 1) {
        if (st->tasks[i].start < 0) {
            continue;
        }
        if (count >= max_rows) {
            break;
        }
        rows[count] = &st->tasks[i];
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(Task *), compare_start);
    return count;
}

int range_query(Store *st, long long low, long long high, Task *rows[], int max_rows) {
    Task *all[MAX_TASKS];
    int total = by_start(st, all, MAX_TASKS);
    int count = 0;
    for (int i = 0; i < total; i += 1) {
        if (all[i]->start >= low && all[i]->start < high) {
            if (count >= max_rows) {
                break;
            }
            rows[count] = all[i];
            count += 1;
        }
    }
    return count;
}
