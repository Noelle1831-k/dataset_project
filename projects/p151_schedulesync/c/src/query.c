#include "app.h"

static bool task_overlap(const Task *task, long long begin, long long end) {
    if (begin >= end) {
        return false;
    }
    long long finish = (long long)task->start + task->duration;
    return (long long)task->start < end && finish > begin;
}

static int compare_rows(const void *left, const void *right) {
    const Task *a = *(Task *const *)left;
    const Task *b = *(Task *const *)right;
    if (a->start != b->start) {
        return a->start < b->start ? -1 : 1;
    }
    if (a->ident != b->ident) {
        return a->ident < b->ident ? -1 : 1;
    }
    return 0;
}

int query_collect(Store *store, long long begin, long long end,
                  int min_priority, bool has_minimum, Task **rows, int cap) {
    int count = 0;
    for (int index = 0; index < store->count; index += 1) {
        Task *task = store->items[index];
        if (!task_overlap(task, begin, end)) {
            continue;
        }
        if (has_minimum && task->priority < min_priority) {
            continue;
        }
        if (count < cap) {
            rows[count] = task;
            count += 1;
        }
    }
    qsort(rows, (size_t)count, sizeof(Task *), compare_rows);
    return count;
}

void query_print(Store *store, FILE *out, long long begin, long long end,
                 int min_priority, bool has_minimum) {
    Task *rows[STORE_CAP];
    int count = query_collect(store, begin, end, min_priority, has_minimum,
                              rows, STORE_CAP);
    fprintf(out, "RESULT %d\n", count);
    for (int index = 0; index < count; index += 1) {
        Task *task = rows[index];
        fprintf(out, "TASK %lld %s %d %d %d %s\n", task->ident, task->title,
                task->priority, task->start, task->duration, task->tag);
    }
}
