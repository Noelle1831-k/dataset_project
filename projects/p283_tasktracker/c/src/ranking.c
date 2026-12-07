#include "app.h"

static const char *rank_status(const Task *task) {
    if (task->progress <= 0) {
        return "PENDING";
    }
    if (task->progress >= 100) {
        return "DONE";
    }
    return "ACTIVE";
}

static bool rank_before(const Task *left, const Task *right) {
    if (left->priority != right->priority) {
        return left->priority > right->priority;
    }
    if (left->progress != right->progress) {
        return left->progress < right->progress;
    }
    if (left->deadline != right->deadline) {
        return left->deadline < right->deadline;
    }
    if (left->duration != right->duration) {
        return left->duration < right->duration;
    }
    return strcmp(left->task_id, right->task_id) < 0;
}

int ranking_order(Store *store, Task **output) {
    int count = 0;
    int index = 0;
    int position = 0;
    while (index < store->count) {
        if (store->items[index].progress < 100) {
            output[count] = &store->items[index];
            count += 1;
        }
        index += 1;
    }
    position = 1;
    while (position < count) {
        Task *key = output[position];
        int slot = position - 1;
        while (slot >= 0 && rank_before(key, output[slot])) {
            output[slot + 1] = output[slot];
            slot -= 1;
        }
        output[slot + 1] = key;
        position += 1;
    }
    return count;
}

void cmd_rank(Store *store, char **parts, int nparts) {
    Task *candidates[MAX_TASKS];
    int limit = 0;
    int total = 0;
    int shown = 0;
    int index = 0;
    if (nparts != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_integer(parts[1], &limit)) {
        printf("ERR NUM\n");
        return;
    }
    if (limit < 1 || limit > 100) {
        printf("ERR DOMAIN\n");
        return;
    }
    total = ranking_order(store, candidates);
    shown = limit < total ? limit : total;
    printf("RANK %d\n", shown);
    while (index < shown) {
        Task *task = candidates[index];
        printf("RANKED %d %s %d %d %d %s\n", index + 1, task->task_id,
               task->priority, task->progress, task->deadline,
               rank_status(task));
        index += 1;
    }
}

void cmd_schedule(Store *store, char **parts, int nparts) {
    Task *candidates[MAX_TASKS];
    int starts[MAX_TASKS];
    int ends[MAX_TASKS];
    int selected[MAX_TASKS];
    int capacity = 0;
    int total = 0;
    int used = 0;
    int late = 0;
    int count = 0;
    int index = 0;
    int position = 0;
    int slot_number = 0;
    if (nparts != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_integer(parts[1], &capacity)) {
        printf("ERR NUM\n");
        return;
    }
    if (capacity < 1 || capacity > 100000) {
        printf("ERR DOMAIN\n");
        return;
    }
    total = ranking_order(store, candidates);
    while (index < total) {
        Task *task = candidates[index];
        selected[index] = 0;
        if (used + task->duration <= capacity) {
            starts[index] = used;
            ends[index] = used + task->duration;
            selected[index] = 1;
            if (ends[index] > task->deadline) {
                late += 1;
            }
            used = ends[index];
            count += 1;
        }
        index += 1;
    }
    printf("SCHEDULE %d %d %d\n", count, used, late);
    while (position < total) {
        Task *task = candidates[position];
        if (selected[position]) {
            slot_number += 1;
            printf("SLOT %d %s %d %d %d\n", slot_number, task->task_id,
                   starts[position], ends[position], task->deadline);
        }
        position += 1;
    }
}
