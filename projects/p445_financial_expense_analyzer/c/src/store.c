#include "app.h"

/* Flat ledgers: expense array, budget array and lookup helpers. */

void store_init(Store *store) {
    store->count = 0;
    store->bcount = 0;
}

int store_find(const Store *store, int eid) {
    int index = 0;
    while (index < store->count) {
        if (store->items[index].eid == eid) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Expense *store_get(Store *store, int eid) {
    int index = store_find(store, eid);
    if (index < 0) {
        return NULL;
    }
    return &store->items[index];
}

bool store_put(Store *store, const Expense *exp) {
    int index = store_find(store, exp->eid);
    if (index >= 0) {
        store->items[index] = *exp;
        return true;
    }
    if (store->count >= MAX_ITEMS) {
        return false;
    }
    store->items[store->count] = *exp;
    store->count += 1;
    return true;
}

bool store_drop(Store *store, int eid, Expense *dropped) {
    int index = store_find(store, eid);
    if (index < 0) {
        return false;
    }
    *dropped = store->items[index];
    int cursor = index;
    while (cursor + 1 < store->count) {
        store->items[cursor] = store->items[cursor + 1];
        cursor += 1;
    }
    store->count -= 1;
    return true;
}

long long store_category_total(const Store *store, const char *cat, long long *seen) {
    long long total = 0;
    long long hits = 0;
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].cat, cat) == 0) {
            total += store->items[index].amount;
            hits += 1;
        }
        index += 1;
    }
    if (seen != NULL) {
        *seen = hits;
    }
    return total;
}

int budget_find(const Store *store, const char *cat) {
    int index = 0;
    while (index < store->bcount) {
        if (strcmp(store->budgets[index].cat, cat) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

long long budget_get(const Store *store, const char *cat, bool *found) {
    int index = budget_find(store, cat);
    if (index < 0) {
        *found = false;
        return 0;
    }
    *found = true;
    return store->budgets[index].limit;
}

void budget_set(Store *store, const char *cat, long long limit, bool *had, long long *prev) {
    int index = budget_find(store, cat);
    if (index >= 0) {
        *had = true;
        *prev = store->budgets[index].limit;
        store->budgets[index].limit = limit;
        return;
    }
    *had = false;
    *prev = 0;
    if (store->bcount < MAX_BUDGETS) {
        strcpy(store->budgets[store->bcount].cat, cat);
        store->budgets[store->bcount].limit = limit;
        store->bcount += 1;
    }
}

void budget_drop(Store *store, const char *cat) {
    int index = budget_find(store, cat);
    if (index < 0) {
        return;
    }
    int cursor = index;
    while (cursor + 1 < store->bcount) {
        store->budgets[cursor] = store->budgets[cursor + 1];
        cursor += 1;
    }
    store->bcount -= 1;
}

static void push_unique(char out[][CAT_LEN], int *count, const char *cat, int max) {
    int index = 0;
    while (index < *count) {
        if (strcmp(out[index], cat) == 0) {
            return;
        }
        index += 1;
    }
    if (*count < max) {
        strcpy(out[*count], cat);
        *count += 1;
    }
}

static int cat_cmp(const void *left, const void *right) {
    return strcmp((const char *)left, (const char *)right);
}

int store_categories(const Store *store, char out[][CAT_LEN], int max) {
    int count = 0;
    int index = 0;
    while (index < store->count) {
        push_unique(out, &count, store->items[index].cat, max);
        index += 1;
    }
    index = 0;
    while (index < store->bcount) {
        push_unique(out, &count, store->budgets[index].cat, max);
        index += 1;
    }
    if (count > 1) {
        qsort(out, (size_t)count, sizeof(out[0]), cat_cmp);
    }
    return count;
}
