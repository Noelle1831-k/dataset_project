#include "app.h"

int store_find(const Store *store, int id) {
    int index = 0;
    while (index < store->expense_count) {
        if (store->expenses[index].id == id) {
            return index;
        }
        index += 1;
    }
    return -1;
}

bool store_add(Store *store, const Expense *expense) {
    if (store->expense_count >= EP_MAX_ITEMS) {
        return false;
    }
    store->expenses[store->expense_count] = *expense;
    store->expense_count += 1;
    return true;
}

bool store_remove(Store *store, int id) {
    int index = store_find(store, id);
    if (index < 0) {
        return false;
    }
    for (int cursor = index; cursor + 1 < store->expense_count; cursor += 1) {
        store->expenses[cursor] = store->expenses[cursor + 1];
    }
    store->expense_count -= 1;
    return true;
}

bool store_replace(Store *store, const Expense *expense) {
    int index = store_find(store, expense->id);
    if (index < 0) {
        return store_add(store, expense);
    }
    store->expenses[index] = *expense;
    return true;
}

int store_find_budget(const Store *store, const char *category) {
    int index = 0;
    while (index < store->budget_count) {
        if (strcmp(store->budgets[index].category, category) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

bool store_set_budget(Store *store, const char *category, long long limit) {
    int index = store_find_budget(store, category);
    if (index >= 0) {
        store->budgets[index].limit = limit;
        return true;
    }
    if (store->budget_count >= EP_MAX_BUDGETS) {
        return false;
    }
    strcpy(store->budgets[store->budget_count].category, category);
    store->budgets[store->budget_count].limit = limit;
    store->budget_count += 1;
    return true;
}

bool store_remove_budget(Store *store, const char *category) {
    int index = store_find_budget(store, category);
    if (index < 0) {
        return false;
    }
    for (int cursor = index; cursor + 1 < store->budget_count; cursor += 1) {
        store->budgets[cursor] = store->budgets[cursor + 1];
    }
    store->budget_count -= 1;
    return true;
}

bool store_has_budget(const Store *store, const char *category) {
    return store_find_budget(store, category) >= 0;
}

long long store_get_budget(const Store *store, const char *category) {
    int index = store_find_budget(store, category);
    if (index < 0) {
        return -1;
    }
    return store->budgets[index].limit;
}
