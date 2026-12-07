#include "app.h"

static bool grow_items(Store *st) {
    if (st->count < st->cap) {
        return true;
    }
    int next = st->cap == 0 ? 8 : st->cap * 2;
    Item **arr = (Item **)realloc(st->items, (size_t)next * sizeof(Item *));
    if (arr == NULL) {
        return false;
    }
    st->items = arr;
    st->cap = next;
    return true;
}

static bool grow_budgets(Store *st) {
    if (st->budget_count < st->budget_cap) {
        return true;
    }
    int next = st->budget_cap == 0 ? 8 : st->budget_cap * 2;
    Budget *arr = (Budget *)realloc(st->budgets, (size_t)next * sizeof(Budget));
    if (arr == NULL) {
        return false;
    }
    st->budgets = arr;
    st->budget_cap = next;
    return true;
}

void store_init(Store *st) {
    st->items = NULL;
    st->count = 0;
    st->cap = 0;
    st->budgets = NULL;
    st->budget_count = 0;
    st->budget_cap = 0;
}

void store_free(Store *st) {
    int i = 0;
    while (i < st->count) {
        free(st->items[i]);
        i++;
    }
    free(st->items);
    free(st->budgets);
    st->items = NULL;
    st->budgets = NULL;
    st->count = 0;
    st->budget_count = 0;
}

Item *store_get(Store *st, int id) {
    int i = 0;
    while (i < st->count) {
        if (st->items[i]->id == id) {
            return st->items[i];
        }
        i++;
    }
    return NULL;
}

bool store_put(Store *st, const Item *item) {
    Item *existing = store_get(st, item->id);
    if (existing != NULL) {
        *existing = *item;
        return true;
    }
    if (!grow_items(st)) {
        return false;
    }
    Item *fresh = (Item *)malloc(sizeof(Item));
    if (fresh == NULL) {
        return false;
    }
    *fresh = *item;
    st->items[st->count] = fresh;
    st->count++;
    return true;
}

Item *store_drop(Store *st, int id) {
    int i = 0;
    while (i < st->count) {
        if (st->items[i]->id == id) {
            Item *hit = st->items[i];
            int j = i;
            while (j + 1 < st->count) {
                st->items[j] = st->items[j + 1];
                j++;
            }
            st->count--;
            return hit;
        }
        i++;
    }
    return NULL;
}

long long store_set_budget(Store *st, const char *cat, long long cents) {
    int i = 0;
    while (i < st->budget_count) {
        if (strcmp(st->budgets[i].name, cat) == 0) {
            long long prev = st->budgets[i].cents;
            st->budgets[i].cents = cents;
            return prev;
        }
        i++;
    }
    long long prev = 0;
    if (!grow_budgets(st)) {
        return prev;
    }
    Budget *slot = &st->budgets[st->budget_count];
    memset(slot, 0, sizeof(Budget));
    strncpy(slot->name, cat, CAT_MAX - 1);
    slot->cents = cents;
    st->budget_count++;
    return prev;
}

long long store_get_budget(Store *st, const char *cat) {
    int i = 0;
    while (i < st->budget_count) {
        if (strcmp(st->budgets[i].name, cat) == 0) {
            return st->budgets[i].cents;
        }
        i++;
    }
    return 0;
}

int store_totals(Store *st, char names[][CAT_MAX], long long *sums, int max) {
    int n = 0;
    int i = 0;
    while (i < st->count) {
        const char *cat = st->items[i]->category;
        int pos = -1;
        int j = 0;
        while (j < n) {
            if (strcmp(names[j], cat) == 0) {
                pos = j;
                break;
            }
            j++;
        }
        if (pos < 0) {
            if (n >= max) {
                return n;
            }
            pos = n;
            memset(names[pos], 0, CAT_MAX);
            strncpy(names[pos], cat, CAT_MAX - 1);
            sums[pos] = 0;
            n++;
        }
        sums[pos] += st->items[i]->amount;
        i++;
    }
    return n;
}

int store_sorted_ids(Store *st, int *ids, int max) {
    int n = 0;
    int i = 0;
    while (i < st->count && n < max) {
        ids[n] = st->items[i]->id;
        n++;
        i++;
    }
    int a = 1;
    while (a < n) {
        int key = ids[a];
        int b = a - 1;
        while (b >= 0 && ids[b] > key) {
            ids[b + 1] = ids[b];
            b--;
        }
        ids[b + 1] = key;
        a++;
    }
    return n;
}
