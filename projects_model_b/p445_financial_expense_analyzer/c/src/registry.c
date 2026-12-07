#include "common.h"

static int reg_compare_names(const void *left, const void *right) {
    const CategoryName *a = (const CategoryName *)left;
    const CategoryName *b = (const CategoryName *)right;
    return strcmp(a->name, b->name);
}

void reg_init(Registry *registry) {
    registry->count = 0;
    registry->budget_count = 0;
}

int reg_find(const Registry *registry, const char *ident) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].ident, ident) == 0) {
            return i;
        }
    }
    return -1;
}

StatusCode reg_add(Registry *registry, const Expense *expense) {
    if (registry->count >= MAX_EXPENSES) {
        return ST_BAD_ARG;
    }
    registry->items[registry->count] = *expense;
    registry->count += 1;
    return ST_OK;
}

StatusCode reg_remove(Registry *registry, const char *ident, Expense *removed) {
    int index = reg_find(registry, ident);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    *removed = registry->items[index];
    for (int i = index; i + 1 < registry->count; ++i) {
        registry->items[i] = registry->items[i + 1];
    }
    registry->count -= 1;
    return ST_OK;
}

void reg_restore(Registry *registry, const Expense *expense) {
    if (registry->count < MAX_EXPENSES) {
        registry->items[registry->count] = *expense;
        registry->count += 1;
    }
}

StatusCode reg_update(Registry *registry, const char *ident, int64_t amount, int day) {
    int index = reg_find(registry, ident);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    registry->items[index].amount = amount;
    registry->items[index].day = day;
    return ST_OK;
}

void reg_set_budget(Registry *registry, const char *category, int64_t limit_cents) {
    for (int i = 0; i < registry->budget_count; ++i) {
        if (strcmp(registry->budgets[i].category, category) == 0) {
            registry->budgets[i].limit_cents = limit_cents;
            return;
        }
    }
    if (registry->budget_count < MAX_BUDGETS) {
        Budget *budget = &registry->budgets[registry->budget_count];
        snprintf(budget->category, sizeof(budget->category), "%s", category);
        budget->limit_cents = limit_cents;
        registry->budget_count += 1;
    }
}

void reg_drop_budget(Registry *registry, const char *category) {
    for (int i = 0; i < registry->budget_count; ++i) {
        if (strcmp(registry->budgets[i].category, category) == 0) {
            for (int j = i; j + 1 < registry->budget_count; ++j) {
                registry->budgets[j] = registry->budgets[j + 1];
            }
            registry->budget_count -= 1;
            return;
        }
    }
}

bool reg_budget(const Registry *registry, const char *category, int64_t *limit_cents) {
    for (int i = 0; i < registry->budget_count; ++i) {
        if (strcmp(registry->budgets[i].category, category) == 0) {
            *limit_cents = registry->budgets[i].limit_cents;
            return true;
        }
    }
    return false;
}

static bool reg_has_name(const CategoryName *names, int count, const char *name) {
    for (int i = 0; i < count; ++i) {
        if (strcmp(names[i].name, name) == 0) {
            return true;
        }
    }
    return false;
}

int reg_names(const Registry *registry, CategoryName *out, int capacity) {
    int count = 0;
    for (int i = 0; i < registry->budget_count && count < capacity; ++i) {
        if (!reg_has_name(out, count, registry->budgets[i].category)) {
            snprintf(out[count].name, sizeof(out[count].name), "%s",
                     registry->budgets[i].category);
            count += 1;
        }
    }
    for (int i = 0; i < registry->count && count < capacity; ++i) {
        if (!reg_has_name(out, count, registry->items[i].category)) {
            snprintf(out[count].name, sizeof(out[count].name), "%s",
                     registry->items[i].category);
            count += 1;
        }
    }
    qsort(out, (size_t)count, sizeof(CategoryName), reg_compare_names);
    return count;
}

int64_t reg_category_total(const Registry *registry, const char *category) {
    int64_t total = 0;
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].category, category) == 0) {
            total += registry->items[i].amount;
        }
    }
    return total;
}

int reg_size(const Registry *registry) {
    return registry->count;
}
