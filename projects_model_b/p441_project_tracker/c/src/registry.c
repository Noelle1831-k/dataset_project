#include "common.h"

void reg_init(Registry *reg) {
    reg->items = NULL;
    reg->count = 0;
    reg->capacity = 0;
}

void reg_free(Registry *reg) {
    for (int i = 0; i < reg->count; i++) {
        free(reg->items[i]);
    }
    free(reg->items);
    reg_init(reg);
}

static bool reg_grow(Registry *reg) {
    if (reg->count < reg->capacity) {
        return true;
    }
    int next = reg->capacity == 0 ? 16 : reg->capacity * 2;
    Project **items = (Project **)realloc(reg->items, (size_t)next * sizeof(Project *));
    if (items == NULL) {
        return false;
    }
    reg->items = items;
    reg->capacity = next;
    return true;
}

bool reg_add(Registry *reg, const Project *project) {
    if (!reg_grow(reg)) {
        return false;
    }
    Project *copy = (Project *)malloc(sizeof(Project));
    if (copy == NULL) {
        return false;
    }
    *copy = *project;
    reg->items[reg->count++] = copy;
    return true;
}

Project *reg_get(Registry *reg, const char *pid) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i]->pid, pid) == 0) {
            return reg->items[i];
        }
    }
    return NULL;
}

bool reg_remove(Registry *reg, const char *pid) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i]->pid, pid) == 0) {
            free(reg->items[i]);
            for (int j = i; j + 1 < reg->count; j++) {
                reg->items[j] = reg->items[j + 1];
            }
            reg->count--;
            return true;
        }
    }
    return false;
}

bool reg_contains(const Registry *reg, const char *pid) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i]->pid, pid) == 0) {
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

void reg_restore(Registry *reg, const Project *state, int state_count) {
    for (int i = 0; i < reg->count; i++) {
        free(reg->items[i]);
    }
    reg->count = 0;
    for (int i = 0; i < state_count; i++) {
        reg_add(reg, &state[i]);
    }
}

Project *reg_clone_all(const Registry *reg, int *out_count) {
    Project *state = NULL;
    if (reg->count > 0) {
        state = (Project *)malloc((size_t)reg->count * sizeof(Project));
        if (state == NULL) {
            *out_count = 0;
            return NULL;
        }
        for (int i = 0; i < reg->count; i++) {
            state[i] = *reg->items[i];
        }
    }
    *out_count = reg->count;
    return state;
}

static int reg_compare(const void *left, const void *right) {
    const Project *a = *(const Project *const *)left;
    const Project *b = *(const Project *const *)right;
    return strcmp(a->pid, b->pid);
}

Project **reg_sorted(const Registry *reg, int *out_count) {
    Project **sorted = NULL;
    if (reg->count > 0) {
        sorted = (Project **)malloc((size_t)reg->count * sizeof(Project *));
        if (sorted == NULL) {
            *out_count = 0;
            return NULL;
        }
        for (int i = 0; i < reg->count; i++) {
            sorted[i] = reg->items[i];
        }
        qsort(sorted, (size_t)reg->count, sizeof(Project *), reg_compare);
    }
    *out_count = reg->count;
    return sorted;
}

void reg_status_counts(const Registry *reg, int64_t counts[3]) {
    counts[0] = 0;
    counts[1] = 0;
    counts[2] = 0;
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i]->status, "OPEN") == 0) {
            counts[0]++;
        } else if (strcmp(reg->items[i]->status, "HOLD") == 0) {
            counts[1]++;
        } else if (strcmp(reg->items[i]->status, "DONE") == 0) {
            counts[2]++;
        }
    }
}
