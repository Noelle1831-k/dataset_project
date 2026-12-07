#include "common.h"

static int cmp_tid(const void *left, const void *right)
{
    const Territory *a = *(const Territory *const *)left;
    const Territory *b = *(const Territory *const *)right;
    return strcmp(a->tid, b->tid);
}

void reg_clear(Registry *reg)
{
    memset(reg, 0, sizeof *reg);
}

void reg_add(Registry *reg, const Territory *territory)
{
    if (reg->count >= MAX_TERRITORIES) return;
    reg->items[reg->count] = *territory;
    ++reg->count;
}

Territory *reg_find(Registry *reg, const char *tid)
{
    int index;
    for (index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].tid, tid) == 0) return &reg->items[index];
    }
    return NULL;
}

const Territory *reg_find_const(const Registry *reg, const char *tid)
{
    int index;
    for (index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].tid, tid) == 0) return &reg->items[index];
    }
    return NULL;
}

int reg_sorted(const Registry *reg, const Territory *out[])
{
    int index;
    int count = reg->count;
    for (index = 0; index < count; ++index) out[index] = &reg->items[index];
    qsort(out, (size_t)count, sizeof(Territory *), cmp_tid);
    return count;
}

int reg_owned_count(const Registry *reg)
{
    int index;
    int count = 0;
    for (index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].owner, "PLAYER") == 0) ++count;
    }
    return count;
}

int64_t reg_total_troops(const Registry *reg)
{
    int index;
    int64_t total = 0;
    for (index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].owner, "PLAYER") == 0) {
            total += reg->items[index].troops;
        }
    }
    return total;
}

int64_t reg_income(const Registry *reg)
{
    int index;
    int64_t total = 0;
    for (index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].owner, "PLAYER") == 0) {
            total += reg->items[index].resource * 2;
        }
    }
    return total;
}
