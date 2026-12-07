#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

void reg_free(Registry *registry) {
    free(registry->expenses.items);
    free(registry->budgets.items);
    memset(registry, 0, sizeof(*registry));
}

static bool reserve_expenses(ExpenseVec *vec, size_t need) {
    if (vec->capacity >= need) {
        return true;
    }
    size_t capacity = vec->capacity == 0 ? 8 : vec->capacity;
    while (capacity < need) {
        capacity *= 2;
    }
    Expense *items = realloc(vec->items, capacity * sizeof(Expense));
    if (items == NULL) {
        return false;
    }
    vec->items = items;
    vec->capacity = capacity;
    return true;
}

static bool reserve_budgets(BudgetVec *vec, size_t need) {
    if (vec->capacity >= need) {
        return true;
    }
    size_t capacity = vec->capacity == 0 ? 8 : vec->capacity;
    while (capacity < need) {
        capacity *= 2;
    }
    Budget *items = realloc(vec->items, capacity * sizeof(Budget));
    if (items == NULL) {
        return false;
    }
    vec->items = items;
    vec->capacity = capacity;
    return true;
}

const Expense *reg_find(const Registry *registry, int64_t ident) {
    for (size_t index = 0; index < registry->expenses.count; ++index) {
        if (registry->expenses.items[index].ident == ident) {
            return &registry->expenses.items[index];
        }
    }
    return NULL;
}

bool reg_contains(const Registry *registry, int64_t ident) {
    return reg_find(registry, ident) != NULL;
}

bool reg_put(Registry *registry, const Expense *expense) {
    for (size_t index = 0; index < registry->expenses.count; ++index) {
        if (registry->expenses.items[index].ident == expense->ident) {
            registry->expenses.items[index] = *expense;
            registry->revision += 1;
            return true;
        }
    }
    if (!reserve_expenses(&registry->expenses, registry->expenses.count + 1)) {
        return false;
    }
    registry->expenses.items[registry->expenses.count] = *expense;
    registry->expenses.count += 1;
    registry->revision += 1;
    return true;
}

bool reg_drop(Registry *registry, int64_t ident) {
    for (size_t index = 0; index < registry->expenses.count; ++index) {
        if (registry->expenses.items[index].ident != ident) {
            continue;
        }
        size_t tail = registry->expenses.count - index - 1;
        memmove(&registry->expenses.items[index], &registry->expenses.items[index + 1],
                tail * sizeof(Expense));
        registry->expenses.count -= 1;
        registry->revision += 1;
        return true;
    }
    return false;
}

bool reg_budget_for(const Registry *registry, const char *period, int64_t *out) {
    for (size_t index = 0; index < registry->budgets.count; ++index) {
        if (strcmp(registry->budgets.items[index].period, period) == 0) {
            *out = registry->budgets.items[index].limit;
            return true;
        }
    }
    return false;
}

void reg_set_budget(Registry *registry, const char *period, int64_t limit) {
    for (size_t index = 0; index < registry->budgets.count; ++index) {
        if (strcmp(registry->budgets.items[index].period, period) == 0) {
            registry->budgets.items[index].limit = limit;
            registry->revision += 1;
            return;
        }
    }
    if (!reserve_budgets(&registry->budgets, registry->budgets.count + 1)) {
        return;
    }
    Budget *budget = &registry->budgets.items[registry->budgets.count];
    snprintf(budget->period, sizeof(budget->period), "%s", period);
    budget->limit = limit;
    registry->budgets.count += 1;
    registry->revision += 1;
}

void reg_clear_budget(Registry *registry, const char *period) {
    for (size_t index = 0; index < registry->budgets.count; ++index) {
        if (strcmp(registry->budgets.items[index].period, period) != 0) {
            continue;
        }
        size_t tail = registry->budgets.count - index - 1;
        memmove(&registry->budgets.items[index], &registry->budgets.items[index + 1],
                tail * sizeof(Budget));
        registry->budgets.count -= 1;
        break;
    }
    registry->revision += 1;
}

int reg_period_rows(const Registry *registry, const char *period, Expense **rows,
                    size_t *count) {
    size_t matches = 0;
    for (size_t index = 0; index < registry->expenses.count; ++index) {
        if (strcmp(registry->expenses.items[index].period, period) == 0) {
            matches += 1;
        }
    }
    *rows = NULL;
    *count = 0;
    if (matches == 0) {
        return 0;
    }
    Expense *copy = malloc(matches * sizeof(Expense));
    if (copy == NULL) {
        return -1;
    }
    size_t used = 0;
    for (size_t index = 0; index < registry->expenses.count; ++index) {
        if (strcmp(registry->expenses.items[index].period, period) == 0) {
            copy[used] = registry->expenses.items[index];
            used += 1;
        }
    }
    for (size_t outer = 1; outer < matches; ++outer) {
        Expense held = copy[outer];
        size_t inner = outer;
        while (inner > 0 && copy[inner - 1].ident > held.ident) {
            copy[inner] = copy[inner - 1];
            inner -= 1;
        }
        copy[inner] = held;
    }
    *rows = copy;
    *count = matches;
    return 0;
}

size_t reg_expense_count(const Registry *registry) {
    return registry->expenses.count;
}
