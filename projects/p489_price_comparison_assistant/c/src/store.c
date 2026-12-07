#include "app.h"

long long offer_discounted(const Offer *offer) {
    long long cut = (offer->base * offer->coupon) / 10000;
    return offer->base - cut;
}

long long offer_total(const Offer *offer) {
    return offer_discounted(offer) + offer->ship;
}

bool offer_buyable(const Offer *offer) {
    return offer->stock > 0;
}

void store_init(Store *store) {
    store->capacity = STORE_CAP;
    store->count = 0;
    store->items = (Offer *)malloc(sizeof(Offer) * (size_t)store->capacity);
    if (store->items == NULL) {
        store->capacity = 0;
    }
}

void store_free(Store *store) {
    if (store->items != NULL) {
        free(store->items);
        store->items = NULL;
    }
    store->count = 0;
    store->capacity = 0;
}

int store_size(const Store *store) {
    return store->count;
}

bool store_full(const Store *store) {
    return store->count >= store->capacity;
}

Offer *store_get(Store *store, const char *oid) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].oid, oid) == 0) {
            return &store->items[i];
        }
    }
    return NULL;
}

const Offer *store_find(const Store *store, const char *oid) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].oid, oid) == 0) {
            return &store->items[i];
        }
    }
    return NULL;
}

bool store_put(Store *store, const Offer *offer) {
    if (store_get(store, offer->oid) != NULL) {
        return false;
    }
    if (store_full(store)) {
        return false;
    }
    store->items[store->count] = *offer;
    store->count += 1;
    return true;
}

bool store_remove(Store *store, const char *oid, Offer *out) {
    int found = -1;
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].oid, oid) == 0) {
            found = i;
            break;
        }
    }
    if (found < 0) {
        return false;
    }
    if (out != NULL) {
        *out = store->items[found];
    }
    for (int i = found; i + 1 < store->count; i += 1) {
        store->items[i] = store->items[i + 1];
    }
    store->count -= 1;
    return true;
}

bool store_any_product(const Store *store, const char *product) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].product, product) == 0) {
            return true;
        }
    }
    return false;
}
