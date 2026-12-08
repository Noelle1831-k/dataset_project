#include "common.h"

void reg_init(Registry *reg)
{
    reg->count = 0;
}

StatusCode reg_add(Registry *reg, const Task *task)
{
    if (reg_get(reg, task->id) != NULL) {
        return ST_DUPLICATE;
    }
    if (reg->count >= MAX_TASKS) {
        return ST_FULL;
    }
    reg->items[reg->count] = *task;
    reg->count += 1;
    return ST_OK;
}

Task *reg_get(Registry *reg, int64_t task_id)
{
    size_t i = 0;
    for (i = 0; i < reg->count; ++i) {
        if (reg->items[i].id == task_id) {
            return &reg->items[i];
        }
    }
    return NULL;
}

bool reg_remove(Registry *reg, int64_t task_id)
{
    size_t i = 0;
    for (i = 0; i < reg->count; ++i) {
        if (reg->items[i].id == task_id) {
            size_t j = i;
            for (j = i; j + 1 < reg->count; ++j) {
                reg->items[j] = reg->items[j + 1];
            }
            reg->count -= 1;
            return true;
        }
    }
    return false;
}

size_t reg_count(const Registry *reg)
{
    return reg->count;
}

size_t reg_task_list(Registry *reg, Task **out, size_t capacity)
{
    size_t i = 0;
    size_t limit = reg->count < capacity ? reg->count : capacity;
    for (i = 0; i < limit; ++i) {
        out[i] = &reg->items[i];
    }
    return limit;
}

void reg_counts(const Registry *reg, int64_t *pending, int64_t *planned)
{
    size_t i = 0;
    int64_t waiting = 0;
    for (i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].status, "PENDING") == 0) {
            waiting += 1;
        }
    }
    *pending = waiting;
    *planned = (int64_t)reg->count - waiting;
}

int64_t reg_total_duration(const Registry *reg)
{
    size_t i = 0;
    int64_t total = 0;
    for (i = 0; i < reg->count; ++i) {
        total += reg->items[i].duration;
    }
    return total;
}

StatusCode reg_snapshot(const Registry *reg, Task **out, size_t *count)
{
    size_t bytes = reg->count * sizeof(Task);
    *out = NULL;
    *count = reg->count;
    if (reg->count == 0) {
        return ST_OK;
    }
    *out = (Task *)malloc(bytes);
    if (*out == NULL) {
        return ST_FULL;
    }
    memcpy(*out, reg->items, bytes);
    return ST_OK;
}

void reg_restore(Registry *reg, const Task *items, size_t count)
{
    size_t limit = count < MAX_TASKS ? count : MAX_TASKS;
    if (limit > 0) {
        memcpy(reg->items, items, limit * sizeof(Task));
    }
    reg->count = limit;
}
