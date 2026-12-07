#include "common.h"

static int reg_grow_tasks(Registry *reg) {
    int next = reg->cap == 0 ? 8 : reg->cap * 2;
    Task *grown = (Task *)realloc(reg->tasks, (size_t)next * sizeof(Task));
    if (grown == NULL) {
        return 0;
    }
    reg->tasks = grown;
    reg->cap = next;
    return 1;
}

static void reg_rebuild(Registry *reg) {
    reg->total_dur = 0;
    reg->tag_count = 0;
    for (int i = 0; i < 6; ++i) {
        reg->pri_counts[i] = 0;
    }
    for (int i = 0; i < reg->count; ++i) {
        Task *task = &reg->tasks[i];
        reg->total_dur += task->dur;
        if (task->pri >= 0 && task->pri < 6) {
            reg->pri_counts[task->pri] += 1;
        }
        int found = -1;
        for (int j = 0; j < reg->tag_count; ++j) {
            if (strcmp(reg->tags[j].tag, task->tag) == 0) {
                found = j;
                break;
            }
        }
        if (found < 0) {
            if (reg->tag_count >= reg->tag_cap) {
                int next = reg->tag_cap == 0 ? 8 : reg->tag_cap * 2;
                TagCount *tags = (TagCount *)realloc(reg->tags,
                                                     (size_t)next * sizeof(TagCount));
                if (tags == NULL) {
                    continue;
                }
                reg->tags = tags;
                reg->tag_cap = next;
            }
            found = reg->tag_count;
            (void)snprintf(reg->tags[found].tag, sizeof(reg->tags[found].tag), "%s",
                           task->tag);
            reg->tags[found].count = 0;
            reg->tag_count += 1;
        }
        reg->tags[found].count += 1;
    }
}

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(Registry));
    reg->cap = 8;
    reg->tasks = (Task *)calloc((size_t)reg->cap, sizeof(Task));
    reg->tag_cap = 8;
    reg->tags = (TagCount *)calloc((size_t)reg->tag_cap, sizeof(TagCount));
}

void reg_free(Registry *reg) {
    free(reg->tasks);
    free(reg->tags);
    memset(reg, 0, sizeof(Registry));
}

int reg_size(const Registry *reg) {
    return reg->count;
}

int reg_has(const Registry *reg, const char *tid) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->tasks[i].tid, tid) == 0) {
            return 1;
        }
    }
    return 0;
}

Task *reg_get(Registry *reg, const char *tid) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->tasks[i].tid, tid) == 0) {
            return &reg->tasks[i];
        }
    }
    return NULL;
}

int reg_insert(Registry *reg, const Task *task) {
    if (reg_has(reg, task->tid)) {
        return 0;
    }
    if (reg->count >= reg->cap && !reg_grow_tasks(reg)) {
        return 0;
    }
    reg->tasks[reg->count] = *task;
    reg->count += 1;
    reg_rebuild(reg);
    return 1;
}

int reg_replace(Registry *reg, const Task *task) {
    Task *found = reg_get(reg, task->tid);
    if (found == NULL) {
        return 0;
    }
    *found = *task;
    reg_rebuild(reg);
    return 1;
}

int reg_delete(Registry *reg, const char *tid, Task *removed) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->tasks[i].tid, tid) == 0) {
            if (removed != NULL) {
                *removed = reg->tasks[i];
            }
            for (int j = i; j + 1 < reg->count; ++j) {
                reg->tasks[j] = reg->tasks[j + 1];
            }
            reg->count -= 1;
            reg_rebuild(reg);
            return 1;
        }
    }
    return 0;
}

Task *reg_all(const Registry *reg) {
    if (reg->count == 0) {
        return NULL;
    }
    Task *copy = (Task *)malloc((size_t)reg->count * sizeof(Task));
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, reg->tasks, (size_t)reg->count * sizeof(Task));
    return copy;
}

Task *reg_snapshot(const Registry *reg) {
    return reg_all(reg);
}

int reg_restore(Registry *reg, const Task *tasks, int count) {
    free(reg->tasks);
    reg->cap = count > 8 ? count : 8;
    reg->tasks = (Task *)calloc((size_t)reg->cap, sizeof(Task));
    reg->count = 0;
    for (int i = 0; i < count; ++i) {
        reg->tasks[i] = tasks[i];
    }
    reg->count = count;
    reg_rebuild(reg);
    return reg->count;
}

int64_t reg_total_duration(const Registry *reg) {
    return reg->total_dur;
}
