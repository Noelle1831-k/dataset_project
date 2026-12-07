#include "app.h"

long long trunc_div(long long numerator, long long denominator) {
    if (denominator == 0) {
        return 0;
    }
    long long magnitude = llabs(numerator) / llabs(denominator);
    if ((numerator < 0) != (denominator < 0)) {
        return -magnitude;
    }
    return magnitude;
}

long long margin_bp(long long revenue, long long cost) {
    long long profit = revenue - cost;
    return trunc_div(profit * 10000LL, revenue);
}

bool store_init(Store *store) {
    store->capacity = 8;
    store->count = 0;
    store->items = (Product *)malloc(store->capacity * sizeof(Product));
    return store->items != NULL;
}

void store_free(Store *store) {
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

bool store_add(Store *store, const Product *product) {
    if (store_find(store, product->pid) != NULL) {
        return false;
    }
    if (store->count >= store->capacity) {
        size_t next_capacity = store->capacity * 2;
        Product *next = (Product *)realloc(store->items, next_capacity * sizeof(Product));
        if (next == NULL) {
            return false;
        }
        store->items = next;
        store->capacity = next_capacity;
    }
    store->items[store->count] = *product;
    store->count += 1;
    return true;
}

Product *store_find(Store *store, const char *pid) {
    for (size_t index = 0; index < store->count; index += 1) {
        if (strcmp(store->items[index].pid, pid) == 0) {
            return &store->items[index];
        }
    }
    return NULL;
}

bool store_remove(Store *store, const char *pid, Product *removed) {
    for (size_t index = 0; index < store->count; index += 1) {
        if (strcmp(store->items[index].pid, pid) == 0) {
            if (removed != NULL) {
                *removed = store->items[index];
            }
            if (index + 1 < store->count) {
                memmove(&store->items[index], &store->items[index + 1],
                        (store->count - index - 1) * sizeof(Product));
            }
            store->count -= 1;
            return true;
        }
    }
    return false;
}

void store_replace(Store *store, const Product *product) {
    Product *existing = store_find(store, product->pid);
    if (existing != NULL) {
        *existing = *product;
        return;
    }
    store_add(store, product);
}
