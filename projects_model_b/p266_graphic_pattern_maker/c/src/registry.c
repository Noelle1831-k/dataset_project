#include "common.h"

void reg_init(Registry *reg)
{
    memset(reg, 0, sizeof(*reg));
}

Pattern *reg_find(Registry *reg, const char *id)
{
    for (int i = 0; i < reg->count; i += 1) {
        if (strcmp(reg->items[i].id, id) == 0) return &reg->items[i];
    }
    return NULL;
}

void reg_add(Registry *reg, const Pattern *pattern)
{
    if (reg->count < MAX_PATTERNS) reg->items[reg->count++] = *pattern;
}

void reg_remove(Registry *reg, const char *id)
{
    for (int i = 0; i < reg->count; i += 1) {
        if (strcmp(reg->items[i].id, id) == 0) {
            for (int j = i + 1; j < reg->count; j += 1) reg->items[j - 1] = reg->items[j];
            reg->count -= 1;
            return;
        }
    }
}

void reg_replace(Registry *reg, const Pattern *pattern)
{
    Pattern *found = reg_find(reg, pattern->id);
    if (found != NULL) *found = *pattern;
}

static int compare_ids(const void *left, const void *right)
{
    const Pattern *a = (const Pattern *)left;
    const Pattern *b = (const Pattern *)right;
    return strcmp(a->id, b->id);
}

int reg_all(Registry *reg, Pattern out[MAX_PATTERNS])
{
    for (int i = 0; i < reg->count; i += 1) out[i] = reg->items[i];
    qsort(out, (size_t)reg->count, sizeof(Pattern), compare_ids);
    return reg->count;
}
