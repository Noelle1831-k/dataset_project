#include "app.h"

static const State *g_order_state = NULL;

static int cmp_emp_id(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int cmp_sku_key(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return strcmp(g_order_state->skus[a].sku, g_order_state->skus[b].sku);
}

void state_reset(State *state, ll cash, ll capacity) {
    state->initialized = true;
    state->cash = cash;
    state->capacity = capacity;
    state->tick = 0;
    state->marketing = 0;
    state->profit = 0;
    state->revenue = 0;
    state->emp_count = 0;
    state->sku_count = 0;
}

ll state_level(const State *state) {
    ll tier = state->marketing / 5000;
    if (tier > 9) {
        return 9;
    }
    return tier;
}

ll state_stock_total(const State *state) {
    ll total = 0;
    int i = 0;
    while (i < state->sku_count) {
        total += state->skus[i].qty;
        i += 1;
    }
    return total;
}

ll state_basis_total(const State *state) {
    ll total = 0;
    int i = 0;
    while (i < state->sku_count) {
        total += state->skus[i].basis;
        i += 1;
    }
    return total;
}

ll state_payroll(const State *state) {
    ll total = 0;
    int i = 0;
    while (i < state->emp_count) {
        total += state->employees[i].salary;
        i += 1;
    }
    return total;
}

int state_find_emp(const State *state, int emp_id) {
    int i = 0;
    while (i < state->emp_count) {
        if (state->employees[i].id == emp_id) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int state_find_sku(const State *state, const char *key) {
    int i = 0;
    while (i < state->sku_count) {
        if (strcmp(state->skus[i].sku, key) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int state_emp_ids(const State *state, int ids[], int max) {
    int count = 0;
    int i = 0;
    while (i < state->emp_count && count < max) {
        ids[count] = state->employees[i].id;
        count += 1;
        i += 1;
    }
    qsort(ids, (size_t)count, sizeof(int), cmp_emp_id);
    return count;
}

int state_sku_order(const State *state, int order[], int max) {
    int count = 0;
    int i = 0;
    while (i < state->sku_count && count < max) {
        order[count] = i;
        count += 1;
        i += 1;
    }
    g_order_state = state;
    qsort(order, (size_t)count, sizeof(int), cmp_sku_key);
    g_order_state = NULL;
    return count;
}
