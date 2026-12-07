#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
}

Task *reg_find(Registry *reg, const char *id) {
    for (size_t index = 0; index < reg->count; ++index) {
        if (strcmp(reg->tasks[index].id, id) == 0) {
            return &reg->tasks[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *reg, const Task *task) {
    if (reg->count >= TASK_CAP || reg_find(reg, task->id) != NULL) {
        return false;
    }
    reg->tasks[reg->count] = *task;
    reg->count += 1;
    return true;
}

bool reg_remove(Registry *reg, const char *id) {
    for (size_t index = 0; index < reg->count; ++index) {
        if (strcmp(reg->tasks[index].id, id) != 0) {
            continue;
        }
        size_t tail = reg->count - index - 1;
        if (tail > 0) {
            memmove(&reg->tasks[index], &reg->tasks[index + 1],
                    tail * sizeof(Task));
        }
        reg->count -= 1;
        return true;
    }
    return false;
}

void reg_snapshot(const Registry *reg, Registry *out) {
    *out = *reg;
}

void reg_restore(Registry *reg, const Registry *snapshot) {
    *reg = *snapshot;
}

size_t reg_size(const Registry *reg) {
    return reg->count;
}

size_t reg_done_count(const Registry *reg) {
    size_t total = 0;
    for (size_t index = 0; index < reg->count; ++index) {
        if (reg->tasks[index].status == 1) {
            total += 1;
        }
    }
    return total;
}

int reg_total_duration(const Registry *reg) {
    int total = 0;
    for (size_t index = 0; index < reg->count; ++index) {
        total += reg->tasks[index].duration;
    }
    return total;
}

int64_t reg_total_score(const Registry *reg) {
    int64_t total = 0;
    for (size_t index = 0; index < reg->count; ++index) {
        total += dom_score(&reg->tasks[index]);
    }
    return total;
}
