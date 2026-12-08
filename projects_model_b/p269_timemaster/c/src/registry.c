#include "common.h"

void reg_reset(Registry *registry, int64_t budget) {
    registry->count = 0;
    registry->budget = budget;
    registry->seq = 0;
    registry->initialized = true;
}

Task *reg_find(Registry *registry, const char *tid) {
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->tasks[index].tid, tid) == 0) {
            return &registry->tasks[index];
        }
    }
    return NULL;
}

void reg_add(Registry *registry, const Task *task) {
    if (registry->count >= MAX_TASKS) {
        return;
    }
    registry->tasks[registry->count] = *task;
    ++registry->count;
}

int reg_remove(Registry *registry, Task *task) {
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (&registry->tasks[index] == task) {
            if (index + 1 < registry->count) {
                memmove(&registry->tasks[index], &registry->tasks[index + 1],
                        (size_t)(registry->count - index - 1) * sizeof(Task));
            }
            --registry->count;
            return index;
        }
    }
    return -1;
}

void reg_insert(Registry *registry, int index, const Task *task) {
    int where = index;
    if (where < 0 || where > registry->count) {
        where = registry->count;
    }
    if (registry->count >= MAX_TASKS) {
        return;
    }
    if (where < registry->count) {
        memmove(&registry->tasks[where + 1], &registry->tasks[where],
                (size_t)(registry->count - where) * sizeof(Task));
    }
    registry->tasks[where] = *task;
    ++registry->count;
}

void reg_totals(const Registry *registry, Totals *totals) {
    int index;
    memset(totals, 0, sizeof(*totals));
    for (index = 0; index < registry->count; ++index) {
        const Task *task = &registry->tasks[index];
        const char *status = dom_status(task);
        if (strcmp(status, TASK_PENDING) == 0) {
            ++totals->pending;
        } else if (strcmp(status, TASK_ACTIVE) == 0) {
            ++totals->active;
        } else {
            ++totals->done;
        }
        totals->planned += task->duration;
        totals->used += task->progress;
    }
}

int reg_collect(Registry *registry, const char *status, Task **output,
                int cap) {
    int index;
    int count = 0;
    for (index = 0; index < registry->count && count < cap; ++index) {
        Task *task = &registry->tasks[index];
        if (status == NULL || strcmp(dom_status(task), status) == 0) {
            output[count] = task;
            ++count;
        }
    }
    return count;
}
