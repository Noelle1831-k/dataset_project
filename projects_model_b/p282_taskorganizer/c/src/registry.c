#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
}

Task *reg_get(Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].id, id) == 0) return &reg->items[i];
    }
    return NULL;
}

StatusCode reg_add(Registry *reg, const Task *task, const char **err) {
    if (reg_get(reg, task->id) != NULL) { *err = "DUP"; return ST_BAD_ARG; }
    if (reg->count >= MAX_TASKS) { *err = "CAPACITY"; return ST_BAD_ARG; }
    reg->items[reg->count++] = *task;
    *err = NULL;
    return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *id, Task *out, const char **err) {
    int i;
    for (i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].id, id) == 0) {
            *out = reg->items[i];
            memmove(&reg->items[i], &reg->items[i + 1], (size_t)(reg->count - i - 1) * sizeof(Task));
            reg->count--;
            *err = NULL;
            return ST_OK;
        }
    }
    *err = "NOT_FOUND";
    return ST_NOT_FOUND;
}

Task *reg_find_conflict(const Registry *reg, const Task *candidate, const char *exclude) {
    int i;
    for (i = 0; i < reg->count; i++) {
        Task *task = (Task *)&reg->items[i];
        if (strcmp(task->id, exclude) == 0 || task->done || candidate->done) continue;
        if (dom_overlaps(task, candidate)) return task;
    }
    return NULL;
}

void reg_clone(const Registry *source, Registry *target) {
    memcpy(target, source, sizeof(Registry));
}

Counts reg_counters(const Registry *reg) {
    Counts counts = {0, 0, 0};
    for (int i = 0; i < reg->count; i++) {
        counts.total++;
        if (reg->items[i].done) counts.done++;
        else counts.pending++;
    }
    return counts;
}
