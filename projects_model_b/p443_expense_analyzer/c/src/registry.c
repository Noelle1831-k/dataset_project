#include "common.h"

static int find_expense_index(const Registry *registry, const char *id)
{
    int i;
    for (i = 0; i < MAX_EXPENSES; i++) {
        if (registry->expenses[i].used &&
            strcmp(registry->expenses[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

static int find_budget_index(const Registry *registry, const char *category)
{
    int i;
    for (i = 0; i < MAX_BUDGETS; i++) {
        if (registry->budgets[i].used &&
            strcmp(registry->budgets[i].category, category) == 0) {
            return i;
        }
    }
    return -1;
}

static int compare_names(const void *left, const void *right)
{
    const char *a = (const char *)left;
    const char *b = (const char *)right;
    return strcmp(a, b);
}

void reg_init(Registry *registry)
{
    memset(registry, 0, sizeof(*registry));
}

int reg_expense_count(const Registry *registry)
{
    return registry->expense_count;
}

bool reg_has_expense(const Registry *registry, const char *id)
{
    return find_expense_index(registry, id) >= 0;
}

const Expense *reg_get_expense(const Registry *registry, const char *id)
{
    int index = find_expense_index(registry, id);
    return index < 0 ? NULL : &registry->expenses[index];
}

StatusCode reg_add_expense(Registry *registry, const Expense *expense)
{
    int slot = -1;
    int i;
    if (reg_has_expense(registry, expense->id) ||
        registry->expense_count >= MAX_EXPENSES) {
        return ST_BAD_ARG;
    }
    for (i = 0; i < MAX_EXPENSES; i++) {
        if (!registry->expenses[i].used) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        return ST_EMPTY;
    }
    registry->expenses[slot] = *expense;
    registry->expenses[slot].used = true;
    registry->expense_count++;
    return ST_OK;
}

StatusCode reg_replace_expense(Registry *registry, const Expense *expense)
{
    int index = find_expense_index(registry, expense->id);
    if (index >= 0) {
        registry->expenses[index] = *expense;
        registry->expenses[index].used = true;
        return ST_OK;
    }
    return reg_add_expense(registry, expense);
}

StatusCode reg_remove_expense(Registry *registry, const char *id)
{
    int index = find_expense_index(registry, id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    registry->expenses[index].used = false;
    registry->expense_count--;
    return ST_OK;
}

int reg_budget_count(const Registry *registry)
{
    return registry->budget_count;
}

int reg_find_budget(const Registry *registry, const char *category)
{
    return find_budget_index(registry, category);
}

int64_t reg_budget_limit(const Registry *registry, const char *category)
{
    int index = find_budget_index(registry, category);
    return index < 0 ? -1 : registry->budgets[index].limit;
}

StatusCode reg_set_budget(Registry *registry, const Budget *budget)
{
    int index = find_budget_index(registry, budget->category);
    if (index >= 0) {
        registry->budgets[index].limit = budget->limit;
        return ST_OK;
    }
    if (registry->budget_count >= MAX_BUDGETS) {
        return ST_EMPTY;
    }
    {
        int slot = -1;
        int i;
        for (i = 0; i < MAX_BUDGETS; i++) {
            if (!registry->budgets[i].used) {
                slot = i;
                break;
            }
        }
        if (slot < 0) {
            return ST_EMPTY;
        }
        registry->budgets[slot] = *budget;
        registry->budgets[slot].used = true;
    }
    registry->budget_count++;
    return ST_OK;
}

StatusCode reg_clear_budget(Registry *registry, const char *category)
{
    int index = find_budget_index(registry, category);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    registry->budgets[index].used = false;
    registry->budget_count--;
    return ST_OK;
}

bool reg_has_category(const Registry *registry, const char *category)
{
    int i;
    if (find_budget_index(registry, category) >= 0) {
        return true;
    }
    for (i = 0; i < MAX_EXPENSES; i++) {
        if (registry->expenses[i].used &&
            strcmp(registry->expenses[i].category, category) == 0) {
            return true;
        }
    }
    return false;
}

int64_t reg_total_spend(const Registry *registry)
{
    int64_t total = 0;
    int i;
    for (i = 0; i < MAX_EXPENSES; i++) {
        if (registry->expenses[i].used) {
            total += registry->expenses[i].amount;
        }
    }
    return total;
}

int64_t reg_spend_for(const Registry *registry, const char *category)
{
    int64_t total = 0;
    int i;
    for (i = 0; i < MAX_EXPENSES; i++) {
        if (registry->expenses[i].used &&
            strcmp(registry->expenses[i].category, category) == 0) {
            total += registry->expenses[i].amount;
        }
    }
    return total;
}

int64_t reg_budget_total(const Registry *registry)
{
    int64_t total = 0;
    int i;
    for (i = 0; i < MAX_BUDGETS; i++) {
        if (registry->budgets[i].used) {
            total += registry->budgets[i].limit;
        }
    }
    return total;
}

static void add_name(char names[][MAX_CAT + 1], int *count, int maximum,
                     const char *category)
{
    int i;
    if (*count >= maximum) {
        return;
    }
    for (i = 0; i < *count; i++) {
        if (strcmp(names[i], category) == 0) {
            return;
        }
    }
    strcpy(names[*count], category);
    (*count)++;
}

int reg_collect_categories(const Registry *registry,
                           char names[][MAX_CAT + 1], int maximum)
{
    int count = 0;
    int i;
    for (i = 0; i < MAX_BUDGETS; i++) {
        if (registry->budgets[i].used) {
            add_name(names, &count, maximum, registry->budgets[i].category);
        }
    }
    for (i = 0; i < MAX_EXPENSES; i++) {
        if (registry->expenses[i].used) {
            add_name(names, &count, maximum, registry->expenses[i].category);
        }
    }
    qsort(names, (size_t)count, sizeof(names[0]), compare_names);
    return count;
}
