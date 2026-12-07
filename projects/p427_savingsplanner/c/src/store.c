#include "app.h"

static int cmp_long_long(const void *a, const void *b) {
    long long left = *(const long long *)a;
    long long right = *(const long long *)b;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int cmp_account_ptr(const void *a, const void *b) {
    const Account *left = *(Account *const *)a;
    const Account *right = *(Account *const *)b;
    return strcmp(left->id, right->id);
}

void store_init(Store *store) {
    memset(store->slots, 0, sizeof(store->slots));
    store->count = 0;
    store->op_count = 0;
}

Account *store_find(Store *store, const char *id) {
    int i = 0;
    while (i < MAX_ACCOUNTS) {
        if (store->slots[i].used && strcmp(store->slots[i].acc.id, id) == 0) {
            return &store->slots[i].acc;
        }
        i += 1;
    }
    return NULL;
}

int store_add(Store *store, const char *id, const char *name, long long target) {
    int i = 0;
    while (i < MAX_ACCOUNTS) {
        if (!store->slots[i].used) {
            Account *acc = &store->slots[i].acc;
            memset(acc, 0, sizeof(Account));
            snprintf(acc->id, sizeof(acc->id), "%s", id);
            snprintf(acc->name, sizeof(acc->name), "%s", name);
            acc->balance = 0;
            acc->target = target;
            store->slots[i].used = 1;
            store->count += 1;
            return i;
        }
        i += 1;
    }
    return -1;
}

void store_remove(Store *store, const char *id) {
    int i = 0;
    while (i < MAX_ACCOUNTS) {
        if (store->slots[i].used && strcmp(store->slots[i].acc.id, id) == 0) {
            store->slots[i].used = 0;
            store->count -= 1;
            return;
        }
        i += 1;
    }
}

int store_count(Store *store) {
    return store->count;
}

int store_is_full(Store *store) {
    return store->count >= MAX_ACCOUNTS;
}

int store_snapshot(Store *store, Account **out) {
    int n = 0;
    int i = 0;
    while (i < MAX_ACCOUNTS) {
        if (store->slots[i].used) {
            out[n] = &store->slots[i].acc;
            n += 1;
        }
        i += 1;
    }
    if (n > 1) {
        qsort(out, (size_t)n, sizeof(Account *), cmp_account_ptr);
    }
    return n;
}

void store_totals(Store *store, long long *balance, long long *target) {
    long long total_balance = 0;
    long long total_target = 0;
    int i = 0;
    while (i < MAX_ACCOUNTS) {
        if (store->slots[i].used) {
            total_balance += store->slots[i].acc.balance;
            total_target += store->slots[i].acc.target;
        }
        i += 1;
    }
    *balance = total_balance;
    *target = total_target;
}

int store_balances(Store *store, long long *out) {
    int n = 0;
    int i = 0;
    while (i < MAX_ACCOUNTS) {
        if (store->slots[i].used) {
            out[n] = store->slots[i].acc.balance;
            n += 1;
        }
        i += 1;
    }
    if (n > 1) {
        qsort(out, (size_t)n, sizeof(long long), cmp_long_long);
    }
    return n;
}
