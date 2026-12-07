#include "common.h"

static bool ensure_expense_capacity(Registry *registry, size_t needed) {
    if (needed <= registry->expense_capacity) {
        return true;
    }
    size_t capacity = registry->expense_capacity == 0 ? 8 : registry->expense_capacity * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    DomExpense *grown = (DomExpense *)realloc(registry->expenses, capacity * sizeof(DomExpense));
    if (grown == NULL) {
        return false;
    }
    registry->expenses = grown;
    registry->expense_capacity = capacity;
    return true;
}

static bool ensure_budget_capacity(Registry *registry, size_t needed) {
    if (needed <= registry->budget_capacity) {
        return true;
    }
    size_t capacity = registry->budget_capacity == 0 ? 8 : registry->budget_capacity * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    DomBudget *grown = (DomBudget *)realloc(registry->budgets, capacity * sizeof(DomBudget));
    if (grown == NULL) {
        return false;
    }
    registry->budgets = grown;
    registry->budget_capacity = capacity;
    return true;
}

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

void reg_free(Registry *registry) {
    free(registry->expenses);
    free(registry->budgets);
    memset(registry, 0, sizeof(*registry));
}

DomExpense *reg_find(Registry *registry, const char *expense_id) {
    for (size_t index = 0; index < registry->expense_count; ++index) {
        if (strcmp(registry->expenses[index].expense_id, expense_id) == 0) {
            return &registry->expenses[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const DomExpense *expense) {
    DomExpense *existing = reg_find(registry, expense->expense_id);
    if (existing != NULL) {
        *existing = *expense;
        return true;
    }
    if (!ensure_expense_capacity(registry, registry->expense_count + 1)) {
        return false;
    }
    registry->expenses[registry->expense_count++] = *expense;
    return true;
}

bool reg_remove(Registry *registry, const char *expense_id) {
    for (size_t index = 0; index < registry->expense_count; ++index) {
        if (strcmp(registry->expenses[index].expense_id, expense_id) == 0) {
            if (index + 1 < registry->expense_count) {
                memmove(&registry->expenses[index], &registry->expenses[index + 1],
                        (registry->expense_count - index - 1) * sizeof(DomExpense));
            }
            registry->expense_count -= 1;
            return true;
        }
    }
    return false;
}

void reg_set_budget(Registry *registry, const char *category, int64_t limit) {
    for (size_t index = 0; index < registry->budget_count; ++index) {
        if (strcmp(registry->budgets[index].category, category) == 0) {
            registry->budgets[index].limit_cents = limit;
            return;
        }
    }
    if (!ensure_budget_capacity(registry, registry->budget_count + 1)) {
        return;
    }
    DomBudget *budget = &registry->budgets[registry->budget_count++];
    snprintf(budget->category, DOM_TOKEN_CAP, "%s", category);
    budget->limit_cents = limit;
}

int64_t reg_budget_for(const Registry *registry, const char *category) {
    for (size_t index = 0; index < registry->budget_count; ++index) {
        if (strcmp(registry->budgets[index].category, category) == 0) {
            return registry->budgets[index].limit_cents;
        }
    }
    return UNSET_BUDGET;
}

int64_t reg_spend_for(const Registry *registry, const char *scope) {
    int64_t total = 0;
    for (size_t index = 0; index < registry->expense_count; ++index) {
        const DomExpense *expense = &registry->expenses[index];
        if (strcmp(scope, "*") == 0 || strcmp(expense->category, scope) == 0) {
            total += expense->amount_cents;
        }
    }
    return total;
}

size_t reg_active_count(const Registry *registry) {
    return registry->expense_count;
}

static int compare_id(const void *left, const void *right) {
    const DomExpense *a = (const DomExpense *)left;
    const DomExpense *b = (const DomExpense *)right;
    return strcmp(a->expense_id, b->expense_id);
}

DomExpense *reg_active_items(const Registry *registry, size_t *count_out) {
    *count_out = registry->expense_count;
    if (registry->expense_count == 0) {
        return NULL;
    }
    DomExpense *items = (DomExpense *)malloc(registry->expense_count * sizeof(DomExpense));
    if (items == NULL) {
        *count_out = 0;
        return NULL;
    }
    memcpy(items, registry->expenses, registry->expense_count * sizeof(DomExpense));
    qsort(items, registry->expense_count, sizeof(DomExpense), compare_id);
    return items;
}

static void add_category(CategoryName *names, size_t *count, const char *category) {
    for (size_t index = 0; index < *count; ++index) {
        if (strcmp(names[index].name, category) == 0) {
            return;
        }
    }
    snprintf(names[*count].name, DOM_TOKEN_CAP, "%s", category);
    *count += 1;
}

static int compare_name(const void *left, const void *right) {
    const CategoryName *a = (const CategoryName *)left;
    const CategoryName *b = (const CategoryName *)right;
    return strcmp(a->name, b->name);
}

CategoryName *reg_category_names(const Registry *registry, size_t *count_out) {
    size_t maximum = registry->expense_count + registry->budget_count;
    *count_out = 0;
    if (maximum == 0) {
        return NULL;
    }
    CategoryName *names = (CategoryName *)malloc(maximum * sizeof(CategoryName));
    if (names == NULL) {
        return NULL;
    }
    for (size_t index = 0; index < registry->expense_count; ++index) {
        add_category(names, count_out, registry->expenses[index].category);
    }
    for (size_t index = 0; index < registry->budget_count; ++index) {
        add_category(names, count_out, registry->budgets[index].category);
    }
    qsort(names, *count_out, sizeof(CategoryName), compare_name);
    return names;
}

bool reg_snapshot(const Registry *registry, RegistrySnapshot *out) {
    memset(out, 0, sizeof(*out));
    if (registry->expense_count > 0) {
        out->expenses = (DomExpense *)malloc(registry->expense_count * sizeof(DomExpense));
        if (out->expenses == NULL) {
            return false;
        }
        memcpy(out->expenses, registry->expenses, registry->expense_count * sizeof(DomExpense));
        out->expense_count = registry->expense_count;
    }
    if (registry->budget_count > 0) {
        out->budgets = (DomBudget *)malloc(registry->budget_count * sizeof(DomBudget));
        if (out->budgets == NULL) {
            free(out->expenses);
            memset(out, 0, sizeof(*out));
            return false;
        }
        memcpy(out->budgets, registry->budgets, registry->budget_count * sizeof(DomBudget));
        out->budget_count = registry->budget_count;
    }
    out->revision = registry->revision;
    return true;
}

void reg_restore(Registry *registry, const RegistrySnapshot *snapshot) {
    reg_free(registry);
    if (snapshot->expense_count > 0) {
        registry->expenses = (DomExpense *)malloc(snapshot->expense_count * sizeof(DomExpense));
        if (registry->expenses == NULL) {
            return;
        }
        memcpy(registry->expenses, snapshot->expenses,
               snapshot->expense_count * sizeof(DomExpense));
        registry->expense_count = snapshot->expense_count;
        registry->expense_capacity = snapshot->expense_count;
    }
    if (snapshot->budget_count > 0) {
        registry->budgets = (DomBudget *)malloc(snapshot->budget_count * sizeof(DomBudget));
        if (registry->budgets == NULL) {
            return;
        }
        memcpy(registry->budgets, snapshot->budgets, snapshot->budget_count * sizeof(DomBudget));
        registry->budget_count = snapshot->budget_count;
        registry->budget_capacity = snapshot->budget_count;
    }
    registry->revision = snapshot->revision;
}

void reg_snapshot_free(RegistrySnapshot *snapshot) {
    free(snapshot->expenses);
    free(snapshot->budgets);
    memset(snapshot, 0, sizeof(*snapshot));
}
