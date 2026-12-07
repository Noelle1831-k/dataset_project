#include "common.h"

static bool reg_reserve(Registry *reg, size_t need) {
    if (need <= reg->cap) {
        return true;
    }
    size_t newcap = reg->cap == 0 ? 16 : reg->cap;
    while (newcap < need) {
        newcap *= 2;
    }
    Category *items = (Category *)realloc(reg->items, newcap * sizeof(Category));
    if (items == NULL) {
        return false;
    }
    reg->items = items;
    reg->cap = newcap;
    return true;
}

void reg_init(Registry *reg) {
    reg->items = NULL;
    reg->len = 0;
    reg->cap = 0;
}

void reg_free(Registry *reg) {
    free(reg->items);
    reg->items = NULL;
    reg->len = 0;
    reg->cap = 0;
}

int reg_find(const Registry *reg, const char *name) {
    for (size_t index = 0; index < reg->len; ++index) {
        if (strcmp(reg->items[index].name, name) == 0) {
            return (int)index;
        }
    }
    return -1;
}

bool reg_contains(const Registry *reg, const char *name) {
    return reg_find(reg, name) >= 0;
}

void reg_add(Registry *reg, const Category *category) {
    if (!reg_reserve(reg, reg->len + 1)) {
        fprintf(stderr, "allocation failure\n");
        exit(1);
    }
    reg->items[reg->len] = *category;
    reg->len += 1;
}

void reg_drop(Registry *reg, const char *name) {
    int index = reg_find(reg, name);
    if (index < 0) {
        return;
    }
    size_t pos = (size_t)index;
    if (pos + 1 < reg->len) {
        memmove(&reg->items[pos], &reg->items[pos + 1],
                (reg->len - pos - 1) * sizeof(Category));
    }
    reg->len -= 1;
}

void reg_restore(Registry *reg, const Snapshot *snapshot) {
    Category category;
    dom_restore_category(snapshot, &category);
    int index = reg_find(reg, category.name);
    if (index >= 0) {
        reg->items[(size_t)index] = category;
        return;
    }
    reg_add(reg, &category);
}

Category *reg_require(Registry *reg, const char *name) {
    int index = reg_find(reg, name);
    if (index < 0) {
        return NULL;
    }
    return &reg->items[(size_t)index];
}

size_t reg_count(const Registry *reg) {
    return reg->len;
}

int64_t reg_total_budget(const Registry *reg) {
    int64_t total = 0;
    for (size_t index = 0; index < reg->len; ++index) {
        total += reg->items[index].budget;
    }
    return total;
}

int64_t reg_total_spent(const Registry *reg) {
    int64_t total = 0;
    for (size_t index = 0; index < reg->len; ++index) {
        total += reg->items[index].spent;
    }
    return total;
}

int64_t reg_over_count(const Registry *reg) {
    int64_t total = 0;
    for (size_t index = 0; index < reg->len; ++index) {
        if (reg->items[index].spent > reg->items[index].budget) {
            total += 1;
        }
    }
    return total;
}

static int compare_i64(const void *left, const void *right) {
    int64_t first = *(const int64_t *)left;
    int64_t second = *(const int64_t *)right;
    return (first > second) - (first < second);
}

int reg_budgets(const Registry *reg, int64_t *out, int cap) {
    int count = 0;
    for (size_t index = 0; index < reg->len && count < cap; ++index) {
        out[count] = reg->items[index].budget;
        count += 1;
    }
    qsort(out, (size_t)count, sizeof(int64_t), compare_i64);
    return count;
}
