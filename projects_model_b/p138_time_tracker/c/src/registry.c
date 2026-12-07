#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

Task *reg_find(Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *reg, const Task *task) {
    if (reg->count >= MAX_TASKS) {
        return ST_RANGE;
    }
    if (reg_find(reg, task->id) != NULL) {
        return ST_DUPLICATE;
    }
    reg->items[reg->count] = *task;
    ++reg->count;
    return ST_OK;
}

bool reg_remove(Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) {
            if (i + 1 < reg->count) {
                memmove(&reg->items[i], &reg->items[i + 1],
                        sizeof(Task) * (size_t)(reg->count - i - 1));
            }
            --reg->count;
            return true;
        }
    }
    return false;
}

void reg_restore(Registry *reg, const Task *items, int count) {
    if (count < 0) {
        count = 0;
    }
    if (count > MAX_TASKS) {
        count = MAX_TASKS;
    }
    for (int i = 0; i < count; ++i) {
        reg->items[i] = items[i];
    }
    reg->count = count;
}

int reg_active_count(const Registry *reg) {
    int total = 0;
    for (int i = 0; i < reg->count; ++i) {
        if (reg->items[i].running) {
            ++total;
        }
    }
    return total;
}

int reg_alert_count(const Registry *reg) {
    int total = 0;
    for (int i = 0; i < reg->count; ++i) {
        if (dom_is_alert(&reg->items[i])) {
            ++total;
        }
    }
    return total;
}
