#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
}

Task *reg_get(Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

int reg_add(Registry *reg, const Task *task) {
    if (reg->count >= MAX_TASKS || reg_get(reg, task->id) != NULL) {
        return 0;
    }
    dom_copy_task(&reg->items[reg->count], task);
    reg->count++;
    return 1;
}

int reg_remove(Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].id, id) == 0) {
            for (int next = index; next + 1 < reg->count; next++) {
                dom_copy_task(&reg->items[next], &reg->items[next + 1]);
            }
            reg->count--;
            return 1;
        }
    }
    return 0;
}

int reg_all(const Registry *reg, Task *rows, int max) {
    int count = reg->count < max ? reg->count : max;
    for (int index = 0; index < count; index++) {
        dom_copy_task(&rows[index], &reg->items[index]);
    }
    return count;
}

void reg_snapshot(const Registry *reg, Snapshot *snap) {
    snap->count = reg->count;
    for (int index = 0; index < reg->count; index++) {
        dom_copy_task(&snap->items[index], &reg->items[index]);
    }
}

void reg_restore(Registry *reg, const Snapshot *snap) {
    reg->count = 0;
    for (int index = 0; index < snap->count; index++) {
        reg_add(reg, &snap->items[index]);
    }
}

int64_t reg_count_status(const Registry *reg, TaskStatus status) {
    int64_t total = 0;
    for (int index = 0; index < reg->count; index++) {
        if (dom_status(&reg->items[index]) == status) {
            total++;
        }
    }
    return total;
}

Task *reg_find_conflict(Registry *reg, const char *id, int64_t start, int64_t end) {
    for (int index = 0; index < reg->count; index++) {
        Task *task = &reg->items[index];
        if (strcmp(task->id, id) == 0 || task->length == 0) {
            continue;
        }
        if (dom_status(task) == STATUS_PLANNED && start < task->start + task->length &&
            task->start < end) {
            return task;
        }
    }
    return NULL;
}
