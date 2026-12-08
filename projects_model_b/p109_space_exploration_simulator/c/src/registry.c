#include "common.h"

static int compare_ids(const void *left, const void *right) {
    const Planet *a = *(const Planet *const *)left;
    const Planet *b = *(const Planet *const *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *reg) {
    reg->count = 0;
    reg->capacity = MAX_PLANETS;
}

bool reg_add(Registry *reg, const Planet *planet) {
    if (reg_find(reg, planet->id) != NULL || reg->count >= reg->capacity) {
        return false;
    }
    reg->items[reg->count] = *planet;
    reg->count++;
    return true;
}

bool reg_remove(Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].id, id) == 0) {
            int remaining = reg->count - index - 1;
            if (remaining > 0) {
                memmove(&reg->items[index], &reg->items[index + 1],
                        (size_t)remaining * sizeof(Planet));
            }
            reg->count--;
            return true;
        }
    }
    return false;
}

Planet *reg_find(Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

int reg_sorted(const Registry *reg, const Planet **rows, int max_rows) {
    int count = reg->count < max_rows ? reg->count : max_rows;
    for (int index = 0; index < count; index++) {
        rows[index] = &reg->items[index];
    }
    qsort(rows, (size_t)count, sizeof(const Planet *), compare_ids);
    return count;
}

int reg_status_count(const Registry *reg, const char *status) {
    int total = 0;
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(dom_status(&reg->items[index]), status) == 0) {
            total++;
        }
    }
    return total;
}
