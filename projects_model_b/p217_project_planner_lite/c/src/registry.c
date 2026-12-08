#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
}

Task *reg_get(Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].id, id) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

bool reg_add(Registry *reg, const Task *task) {
    if (reg->count >= MAX_TASKS) {
        return false;
    }
    reg->items[reg->count] = *task;
    reg->count++;
    return true;
}

bool reg_remove(Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].id, id) == 0) {
            for (int j = i; j + 1 < reg->count; j++) {
                reg->items[j] = reg->items[j + 1];
            }
            reg->count--;
            return true;
        }
    }
    return false;
}

int reg_status_count(const Registry *reg, TaskStatus status) {
    int total = 0;
    for (int i = 0; i < reg->count; i++) {
        if (reg->items[i].status == status) {
            total++;
        }
    }
    return total;
}

int64_t reg_status_effort(const Registry *reg, TaskStatus status) {
    int64_t total = 0;
    for (int i = 0; i < reg->count; i++) {
        if (reg->items[i].status == status) {
            total += reg->items[i].est;
        }
    }
    return total;
}
