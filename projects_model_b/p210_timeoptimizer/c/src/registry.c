#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
}

int reg_find(const Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->count; ++i) {
        if (strcmp(reg->tasks[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

StatusCode reg_insert(Registry *reg, const DomTask *task) {
    if (reg_find(reg, task->id) >= 0) {
        return ST_CONFLICT;
    }
    if (reg->count >= MAX_TASKS) {
        return ST_LIMIT;
    }
    reg->tasks[reg->count] = dom_clone(task);
    ++reg->count;
    return ST_OK;
}

StatusCode reg_replace(Registry *reg, const DomTask *task) {
    int index = reg_find(reg, task->id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    reg->tasks[index] = dom_clone(task);
    return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *id, DomTask *removed, int *detached) {
    int index = reg_find(reg, id);
    int i;
    int total = 0;
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    *removed = dom_clone(&reg->tasks[index]);
    --reg->count;
    if (index < reg->count) {
        memmove(&reg->tasks[index], &reg->tasks[index + 1],
                sizeof(DomTask) * (size_t)(reg->count - index));
    }
    *detached = 0;
    for (i = 0; i < reg->count; ++i) {
        DomTask *task = &reg->tasks[i];
        int write = 0;
        int read = 0;
        for (read = 0; read < task->ndeps; ++read) {
            if (strcmp(task->deps[read], id) != 0) {
                if (write != read) {
                    memcpy(task->deps[write], task->deps[read], strlen(task->deps[read]) + 1);
                }
                ++write;
            }
        }
        if (write != task->ndeps) {
            ++total;
        }
        task->ndeps = write;
    }
    *detached = total;
    return ST_OK;
}

bool reg_missing_dep(const Registry *reg, const char *id) {
    return reg_find(reg, id) < 0;
}

bool reg_creates_cycle(const Registry *reg, const char *id,
                       char deps[MAX_DEPS][MAX_ID + 1], int ndeps) {
    char stack[1024][MAX_ID + 1];
    char seen[MAX_TASKS][MAX_ID + 1];
    int top = 0;
    int nseen = 0;
    int i;
    for (i = 0; i < ndeps; ++i) {
        memcpy(stack[top], deps[i], strlen(deps[i]) + 1);
        ++top;
    }
    while (top > 0) {
        char node[MAX_ID + 1];
        int index;
        int found = 0;
        --top;
        memcpy(node, stack[top], strlen(stack[top]) + 1);
        if (strcmp(node, id) == 0) {
            return true;
        }
        for (i = 0; i < nseen; ++i) {
            if (strcmp(seen[i], node) == 0) {
                found = 1;
                break;
            }
        }
        if (found) {
            continue;
        }
        if (nseen < MAX_TASKS) {
            memcpy(seen[nseen], node, strlen(node) + 1);
            ++nseen;
        }
        index = reg_find(reg, node);
        if (index >= 0) {
            int d;
            for (d = 0; d < reg->tasks[index].ndeps; ++d) {
                if (top < 1024) {
                    memcpy(stack[top], reg->tasks[index].deps[d],
                           strlen(reg->tasks[index].deps[d]) + 1);
                    ++top;
                }
            }
        }
    }
    return false;
}
