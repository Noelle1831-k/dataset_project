#include "common.h"

static int reg_reserve(Registry *reg, size_t need)
{
    Project *grown;
    size_t cap = reg->cap ? reg->cap : 8;
    if (need <= reg->cap) {
        return 1;
    }
    while (cap < need) {
        cap *= 2;
    }
    grown = (Project *)realloc(reg->items, cap * sizeof(Project));
    if (!grown) {
        return 0;
    }
    reg->items = grown;
    reg->cap = cap;
    return 1;
}

static int cmp_pid(const void *left, const void *right)
{
    const Project *a = *(Project *const *)left;
    const Project *b = *(Project *const *)right;
    return strcmp(a->pid, b->pid);
}

void reg_init(Registry *reg)
{
    memset(reg, 0, sizeof(*reg));
}

int reg_add(Registry *reg, const Project *project)
{
    size_t i;
    for (i = 0; i < reg->len; i++) {
        if (strcmp(reg->items[i].pid, project->pid) == 0) {
            return 0;
        }
    }
    if (!reg_reserve(reg, reg->len + 1)) {
        return 0;
    }
    reg->items[reg->len] = *project;
    reg->len += 1;
    reg->added += 1;
    return 1;
}

Project *reg_get(Registry *reg, const char *pid)
{
    size_t i;
    for (i = 0; i < reg->len; i++) {
        if (strcmp(reg->items[i].pid, pid) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

int reg_remove(Registry *reg, const char *pid)
{
    size_t i;
    for (i = 0; i < reg->len; i++) {
        if (strcmp(reg->items[i].pid, pid) == 0) {
            memmove(&reg->items[i], &reg->items[i + 1],
                    (reg->len - i - 1) * sizeof(Project));
            reg->len -= 1;
            reg->removed += 1;
            return 1;
        }
    }
    return 0;
}

int64_t reg_count(const Registry *reg)
{
    return (int64_t)reg->len;
}

Project **reg_all_sorted(Registry *reg, size_t *out_count)
{
    Project **rows;
    size_t i;
    *out_count = reg->len;
    if (reg->len == 0) {
        return NULL;
    }
    rows = (Project **)malloc(reg->len * sizeof(Project *));
    if (!rows) {
        *out_count = 0;
        return NULL;
    }
    for (i = 0; i < reg->len; i++) {
        rows[i] = &reg->items[i];
    }
    qsort(rows, reg->len, sizeof(Project *), cmp_pid);
    return rows;
}

Totals reg_totals(const Registry *reg)
{
    Totals sum;
    size_t i;
    memset(&sum, 0, sizeof(sum));
    for (i = 0; i < reg->len; i++) {
        sum.count += 1;
        sum.cues += reg->items[i].cues;
        sum.chars += reg->items[i].chars;
        sum.cost += reg->items[i].cost;
    }
    return sum;
}

int64_t reg_count_status(const Registry *reg, const char *status)
{
    int64_t total = 0;
    size_t i;
    for (i = 0; i < reg->len; i++) {
        if (strcmp(reg->items[i].status, status) == 0) {
            total += 1;
        }
    }
    return total;
}

void reg_free(Registry *reg)
{
    free(reg->items);
    reg->items = NULL;
    reg->len = 0;
    reg->cap = 0;
}
