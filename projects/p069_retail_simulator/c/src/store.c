#include "app.h"

void empty_store(Store *store) {
    memset(store, 0, sizeof(Store));
    store->ready = false;
    store->cash = 0;
    store->fees = 0;
    store->capacity = 0;
    store->fee = 0;
    store->count = 0;
}

void create_store(Store *store, long long cash, int capacity, long long fee) {
    empty_store(store);
    store->ready = true;
    store->cash = cash;
    store->capacity = capacity;
    store->fee = fee;
}

long long effective_price(const Product *product) {
    long long value = product->price * (10000 - product->promo) / 10000;
    if (value < 1) {
        return 1;
    }
    return value;
}

long long product_profit(const Product *product) {
    return product->revenue - product->cost * product->sold;
}

int find_product(const Store *store, const char *product_id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->products[index].id, product_id) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

void copy_word(char *dest, size_t capacity, const char *source) {
    size_t index = 0;
    while (index + 1 < capacity && source[index] != '\0') {
        dest[index] = source[index];
        index += 1;
    }
    dest[index] = '\0';
}

void make_snapshot(const Store *store, Snapshot *snap) {
    snap->cash = store->cash;
    snap->fees = store->fees;
    snap->capacity = store->capacity;
    snap->fee = store->fee;
    snap->count = store->count;
    memcpy(snap->products, store->products,
           (size_t)store->count * sizeof(Product));
}

void restore_snapshot(Store *store, const Snapshot *snap) {
    store->cash = snap->cash;
    store->fees = snap->fees;
    store->capacity = snap->capacity;
    store->fee = snap->fee;
    store->count = snap->count;
    memcpy(store->products, snap->products,
           (size_t)snap->count * sizeof(Product));
}
