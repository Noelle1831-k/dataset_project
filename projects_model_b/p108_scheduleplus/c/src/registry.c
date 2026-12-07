#include "common.h"

static int cmp_by_id(const void *left, const void *right)
{
    const Task *first = (const Task *)left;
    const Task *second = (const Task *)right;
    return strcmp(first->id, second->id);
}

static int cmp_by_rank(const void *left, const void *right)
{
    const Task *first = (const Task *)left;
    const Task *second = (const Task *)right;
    int order = 0;
    if (first->pri != second->pri) {
        return second->pri - first->pri;
    }
    if (first->dur != second->dur) {
        return first->dur - second->dur;
    }
    order = strcmp(first->id, second->id);
    return order;
}

int reg_find(const Registry *reg, const char *id)
{
    int index = 0;
    for (index = 0; index < reg->count; index += 1) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

StatusCode reg_insert(Registry *reg, const Task *task)
{
    const int index = reg_find(reg, task->id);
    if (index >= 0) {
        reg->items[index] = *task;
        return ST_OK;
    }
    if (reg->count >= SCHED_CAP) {
        return ST_RANGE;
    }
    reg->items[reg->count] = *task;
    reg->count += 1;
    return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *id)
{
    const int index = reg_find(reg, id);
    int cursor = 0;
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    for (cursor = index; cursor < reg->count - 1; cursor += 1) {
        reg->items[cursor] = reg->items[cursor + 1];
    }
    reg->count -= 1;
    return ST_OK;
}

int reg_count(const Registry *reg)
{
    return reg->count;
}

void reg_all(const Registry *reg, Task *out, int *out_count)
{
    int index = 0;
    for (index = 0; index < reg->count; index += 1) {
        out[index] = reg->items[index];
    }
    *out_count = reg->count;
    if (reg->count > 1) {
        qsort(out, (size_t)reg->count, sizeof(Task), cmp_by_id);
    }
}

void reg_ranked(const Registry *reg, Task *out, int *out_count)
{
    reg_all(reg, out, out_count);
    if (*out_count > 1) {
        qsort(out, (size_t)*out_count, sizeof(Task), cmp_by_rank);
    }
}

void reg_snapshot(const Registry *reg, Registry *out)
{
    *out = *reg;
}

void reg_restore(Registry *reg, const Registry *snapshot)
{
    *reg = *snapshot;
}

void reg_totals(const Registry *reg, long long *planned, long long *span)
{
    int index = 0;
    int first = -1;
    int last = -1;
    *planned = 0;
    *span = 0;
    for (index = 0; index < reg->count; index += 1) {
        const Task *task = &reg->items[index];
        *planned += task->dur;
        if (first < 0 || task->start < first) {
            first = task->start;
        }
        if (last < 0 || task->start + task->dur > last) {
            last = task->start + task->dur;
        }
    }
    if (first >= 0) {
        *span = last - first;
    }
}
