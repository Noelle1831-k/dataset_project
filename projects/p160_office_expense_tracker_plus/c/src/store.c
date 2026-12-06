#include "app.h"

static void copy_text(char *dest, const char *src) {
    size_t length = strlen(src);
    if (length > 16) {
        length = 16;
    }
    memcpy(dest, src, length);
    dest[length] = '\0';
}

void store_init(Store *store) {
    store->count = 0;
    store->budget_count = 0;
}

int store_count(const Store *store) {
    return store->count;
}

int store_find(const Store *store, const char *id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->expenses[index].id, id) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

int store_has(const Store *store, const char *id) {
    return store_find(store, id) >= 0;
}

Expense *store_get(Store *store, const char *id) {
    int index = store_find(store, id);
    if (index < 0) {
        return NULL;
    }
    return &store->expenses[index];
}

void store_insert(Store *store, const Expense *expense) {
    int index = store_find(store, expense->id);
    if (index >= 0) {
        Expense *slot = &store->expenses[index];
        copy_text(slot->cat, expense->cat);
        slot->amount = expense->amount;
        slot->day = expense->day;
        return;
    }
    if (store->count < MAX_EXPENSES) {
        Expense *slot = &store->expenses[store->count];
        copy_text(slot->id, expense->id);
        copy_text(slot->cat, expense->cat);
        slot->amount = expense->amount;
        slot->day = expense->day;
        store->count += 1;
    }
}

void store_remove(Store *store, const char *id) {
    int index = store_find(store, id);
    if (index < 0) {
        return;
    }
    int pos = index;
    while (pos + 1 < store->count) {
        store->expenses[pos] = store->expenses[pos + 1];
        pos += 1;
    }
    store->count -= 1;
}

void store_set_budget(Store *store, const char *category, long long limit) {
    int index = 0;
    while (index < store->budget_count) {
        if (strcmp(store->budgets[index].cat, category) == 0) {
            store->budgets[index].limit = limit;
            return;
        }
        index += 1;
    }
    if (store->budget_count < MAX_BUDGETS) {
        Budget *slot = &store->budgets[store->budget_count];
        copy_text(slot->cat, category);
        slot->limit = limit;
        store->budget_count += 1;
    }
}

void store_drop_budget(Store *store, const char *category) {
    int index = 0;
    while (index < store->budget_count) {
        if (strcmp(store->budgets[index].cat, category) == 0) {
            int pos = index;
            while (pos + 1 < store->budget_count) {
                store->budgets[pos] = store->budgets[pos + 1];
                pos += 1;
            }
            store->budget_count -= 1;
            return;
        }
        index += 1;
    }
}

int store_budget_of(const Store *store, const char *category, long long *limit) {
    int index = 0;
    while (index < store->budget_count) {
        if (strcmp(store->budgets[index].cat, category) == 0) {
            *limit = store->budgets[index].limit;
            return 1;
        }
        index += 1;
    }
    return 0;
}

int store_category_items(const Store *store, const char *category, Expense *out, int cap) {
    int found = 0;
    int index = 0;
    while (index < store->count && found < cap) {
        if (strcmp(store->expenses[index].cat, category) == 0) {
            out[found] = store->expenses[index];
            found += 1;
        }
        index += 1;
    }
    return found;
}
