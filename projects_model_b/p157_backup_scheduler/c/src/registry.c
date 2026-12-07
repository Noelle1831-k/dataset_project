#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(Registry));
}

Job *reg_find(Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->jobs[index].id, id) == 0) {
            return &reg->jobs[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *reg, const Job *job) {
    if (reg->count >= MAX_JOBS) {
        err_set("LIMIT");
        return ST_BAD_ARG;
    }
    int pos = 0;
    while (pos < reg->count && strcmp(reg->jobs[pos].id, job->id) < 0) {
        pos++;
    }
    if (pos < reg->count) {
        memmove(&reg->jobs[pos + 1], &reg->jobs[pos],
                (size_t)(reg->count - pos) * sizeof(Job));
    }
    reg->jobs[pos] = *job;
    reg->count += 1;
    reg->registers += 1;
    return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->jobs[index].id, id) == 0) {
            if (index + 1 < reg->count) {
                memmove(&reg->jobs[index], &reg->jobs[index + 1],
                        (size_t)(reg->count - index - 1) * sizeof(Job));
            }
            reg->count -= 1;
            reg->removals += 1;
            return ST_OK;
        }
    }
    err_set("NOT_FOUND");
    return ST_NOT_FOUND;
}

void reg_snapshot(const Registry *reg, Job **rows, int *count) {
    *rows = NULL;
    *count = reg->count;
    if (reg->count == 0) {
        return;
    }
    Job *buffer = malloc((size_t)reg->count * sizeof(Job));
    if (buffer == NULL) {
        err_set("EMPTY");
        *count = 0;
        return;
    }
    memcpy(buffer, reg->jobs, (size_t)reg->count * sizeof(Job));
    *rows = buffer;
}

void reg_restore(Registry *reg, const Job *rows, int count) {
    if (count > MAX_JOBS) {
        count = MAX_JOBS;
    }
    if (count > 0 && rows != NULL) {
        memcpy(reg->jobs, rows, (size_t)count * sizeof(Job));
    }
    reg->count = count;
}
