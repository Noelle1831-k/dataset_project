#include "app.h"

void store_init(Store *store) {
    memset(store, 0, sizeof(Store));
}

int store_find(const Store *store, const char *eid) {
    int index = 0;
    while (index < store->item_count) {
        if (strcmp(store->items[index].id, eid) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

bool store_has(const Store *store, const char *eid) {
    return store_find(store, eid) >= 0;
}

const Item *store_get(const Store *store, const char *eid) {
    int index = store_find(store, eid);
    if (index < 0) {
        return NULL;
    }
    return &store->items[index];
}

void store_put(Store *store, const char *eid, const char *cat, long long amount,
               long long date) {
    int index = store_find(store, eid);
    if (index < 0) {
        if (store->item_count >= MAX_ITEMS) {
            return;
        }
        index = store->item_count;
        store->item_count += 1;
    }
    snprintf(store->items[index].id, NAME_SIZE, "%s", eid);
    snprintf(store->items[index].cat, NAME_SIZE, "%s", cat);
    store->items[index].amount = amount;
    store->items[index].date = date;
}

void store_remove(Store *store, const char *eid) {
    int index = store_find(store, eid);
    int cursor = 0;
    if (index < 0) {
        return;
    }
    cursor = index;
    while (cursor + 1 < store->item_count) {
        store->items[cursor] = store->items[cursor + 1];
        cursor += 1;
    }
    store->item_count -= 1;
}

int store_count(const Store *store) {
    return store->item_count;
}

long long store_total(const Store *store) {
    long long accumulated = 0;
    int index = 0;
    while (index < store->item_count) {
        accumulated += store->items[index].amount;
        index += 1;
    }
    return accumulated;
}

int store_category_names(const Store *store, char names[][NAME_SIZE], int max) {
    int count = 0;
    int index = 0;
    while (index < store->item_count && count < max) {
        int probe = 0;
        bool found = false;
        while (probe < count) {
            if (strcmp(names[probe], store->items[index].cat) == 0) {
                found = true;
                break;
            }
            probe += 1;
        }
        if (!found) {
            snprintf(names[count], NAME_SIZE, "%s", store->items[index].cat);
            count += 1;
        }
        index += 1;
    }
    index = 0;
    while (index < store->budget_count && count < max) {
        int probe = 0;
        bool found = false;
        while (probe < count) {
            if (strcmp(names[probe], store->budgets[index].cat) == 0) {
                found = true;
                break;
            }
            probe += 1;
        }
        if (!found) {
            snprintf(names[count], NAME_SIZE, "%s", store->budgets[index].cat);
            count += 1;
        }
        index += 1;
    }
    for (index = 1; index < count; index += 1) {
        char scratch[NAME_SIZE];
        int position = index;
        snprintf(scratch, NAME_SIZE, "%s", names[index]);
        while (position > 0 && strcmp(scratch, names[position - 1]) < 0) {
            snprintf(names[position], NAME_SIZE, "%s", names[position - 1]);
            position -= 1;
        }
        snprintf(names[position], NAME_SIZE, "%s", scratch);
    }
    return count;
}

static int budget_find(const Store *store, const char *cat) {
    int index = 0;
    while (index < store->budget_count) {
        if (strcmp(store->budgets[index].cat, cat) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

void store_set_budget(Store *store, const char *cat, long long limit) {
    int index = budget_find(store, cat);
    if (index < 0) {
        if (store->budget_count >= MAX_BUDGETS) {
            return;
        }
        index = store->budget_count;
        store->budget_count += 1;
    }
    snprintf(store->budgets[index].cat, NAME_SIZE, "%s", cat);
    store->budgets[index].limit = limit;
}

bool store_has_budget(const Store *store, const char *cat) {
    return budget_find(store, cat) >= 0;
}

long long store_budget_of(const Store *store, const char *cat) {
    int index = budget_find(store, cat);
    if (index < 0) {
        return 0;
    }
    return store->budgets[index].limit;
}

void store_drop_budget(Store *store, const char *cat) {
    int index = budget_find(store, cat);
    int cursor = 0;
    if (index < 0) {
        return;
    }
    cursor = index;
    while (cursor + 1 < store->budget_count) {
        store->budgets[cursor] = store->budgets[cursor + 1];
        cursor += 1;
    }
    store->budget_count -= 1;
}
