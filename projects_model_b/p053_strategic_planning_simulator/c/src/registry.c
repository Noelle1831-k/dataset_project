#include "common.h"

static int compare_plan_ids(const void *left, const void *right) {
    const Plan *a = *(Plan *const *)left;
    const Plan *b = *(Plan *const *)right;
    return strcmp(a->pid, b->pid);
}

void reg_init(Registry *reg) {
    reg->items = NULL;
    reg->count = 0;
    reg->cap = 0;
}

void reg_free(Registry *reg) {
    free(reg->items);
    reg->items = NULL;
    reg->count = 0;
    reg->cap = 0;
}

Plan *reg_get(Registry *reg, const char *pid) {
    size_t index;
    for (index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].pid, pid) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *reg, const Plan *plan) {
    if (reg_get(reg, plan->pid) != NULL) {
        return ST_CONFLICT;
    }
    if (reg->count == reg->cap) {
        size_t next_cap = reg->cap == 0 ? 8 : reg->cap * 2;
        Plan *next = (Plan *)realloc(reg->items, next_cap * sizeof(Plan));
        if (next == NULL) {
            return ST_STATE;
        }
        reg->items = next;
        reg->cap = next_cap;
    }
    reg->items[reg->count++] = *plan;
    return ST_OK;
}

size_t reg_count(const Registry *reg) {
    return reg->count;
}

size_t reg_completed_count(const Registry *reg) {
    size_t count = 0;
    size_t index;
    for (index = 0; index < reg->count; index++) {
        if (strcmp(dom_plan_status(&reg->items[index]), "complete") == 0) {
            count++;
        }
    }
    return count;
}

int64_t reg_total_spent(const Registry *reg) {
    int64_t total = 0;
    size_t index;
    for (index = 0; index < reg->count; index++) {
        total += reg->items[index].spent;
    }
    return total;
}

Plan **reg_ordered(Registry *reg, size_t *count) {
    *count = reg->count;
    if (reg->count == 0) {
        return NULL;
    }
    Plan **ordered = (Plan **)malloc(reg->count * sizeof(Plan *));
    if (ordered == NULL) {
        *count = 0;
        return NULL;
    }
    size_t index;
    for (index = 0; index < reg->count; index++) {
        ordered[index] = &reg->items[index];
    }
    qsort(ordered, reg->count, sizeof(Plan *), compare_plan_ids);
    return ordered;
}
