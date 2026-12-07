#include "common.h"

static bool reg_reserve(Registry *reg, int needed) {
    if (needed <= reg->cap) {
        return true;
    }
    int cap = reg->cap > 0 ? reg->cap : 8;
    while (cap < needed) {
        cap *= 2;
    }
    TestCase *items = (TestCase *)realloc(reg->items, sizeof(TestCase) * (size_t)cap);
    if (items == NULL) {
        return false;
    }
    reg->items = items;
    reg->cap = cap;
    return true;
}

static int cmp_case_id(const void *left, const void *right) {
    const TestCase *a = (const TestCase *)left;
    const TestCase *b = (const TestCase *)right;
    return strcmp(a->id, b->id);
}

static int cmp_suite_name(const void *left, const void *right) {
    return strcmp((const char *)left, (const char *)right);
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

bool reg_add(Registry *reg, const TestCase *item) {
    if (reg_find(reg, item->id, NULL) == ST_OK) {
        return false;
    }
    if (!reg_reserve(reg, reg->count + 1)) {
        return false;
    }
    reg->items[reg->count] = *item;
    reg->count += 1;
    return true;
}

StatusCode reg_find(const Registry *reg, const char *id, TestCase *out) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].id, id) == 0) {
            if (out != NULL) {
                *out = reg->items[index];
            }
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

bool reg_remove(Registry *reg, const char *id, TestCase *out) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].id, id) == 0) {
            *out = reg->items[index];
            reg->items[index] = reg->items[reg->count - 1];
            reg->count -= 1;
            return true;
        }
    }
    return false;
}

int reg_total(const Registry *reg) {
    return reg->count;
}

int reg_all_cases(const Registry *reg, TestCase *out, int max_items) {
    int limit = reg->count < max_items ? reg->count : max_items;
    for (int index = 0; index < limit; ++index) {
        out[index] = reg->items[index];
    }
    qsort(out, (size_t)limit, sizeof(TestCase), cmp_case_id);
    return limit;
}

int reg_suite_cases(const Registry *reg, const char *suite, TestCase *out, int max_items) {
    int count = 0;
    for (int index = 0; index < reg->count && count < max_items; ++index) {
        if (strcmp(reg->items[index].suite, suite) == 0) {
            out[count] = reg->items[index];
            count += 1;
        }
    }
    qsort(out, (size_t)count, sizeof(TestCase), cmp_case_id);
    return count;
}

int reg_suite_names(const Registry *reg, char (*names)[NAME_MAX_LEN + 1], int max_items) {
    int count = 0;
    for (int index = 0; index < reg->count; ++index) {
        bool seen = false;
        for (int probe = 0; probe < count; ++probe) {
            if (strcmp(names[probe], reg->items[index].suite) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen && count < max_items) {
            strcpy(names[count], reg->items[index].suite);
            count += 1;
        }
    }
    qsort(names, (size_t)count, sizeof(names[0]), cmp_suite_name);
    return count;
}

void reg_status_counts(const Registry *reg, int counts[STAT_COUNT]) {
    for (int index = 0; index < STAT_COUNT; ++index) {
        counts[index] = 0;
    }
    for (int index = 0; index < reg->count; ++index) {
        counts[reg->items[index].status] += 1;
    }
}

bool reg_restore(Registry *reg, const TestCase *records, int count) {
    reg->count = 0;
    if (!reg_reserve(reg, count)) {
        return false;
    }
    for (int index = 0; index < count; ++index) {
        reg->items[index] = records[index];
    }
    reg->count = count;
    return true;
}
