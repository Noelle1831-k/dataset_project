#include "app.h"

void series_free(Series *series) {
    if (series == NULL) {
        return;
    }
    free(series->values);
    free(series);
}

int store_init(Store *store) {
    store->cap = 16;
    store->len = 0;
    store->items = (Series **)malloc(sizeof(Series *) * store->cap);
    return store->items != NULL;
}

void store_free(Store *store) {
    size_t index = 0;
    while (index < store->len) {
        series_free(store->items[index]);
        index += 1;
    }
    free(store->items);
    store->items = NULL;
    store->len = 0;
    store->cap = 0;
}

Series *store_find(Store *store, int id) {
    size_t index = 0;
    while (index < store->len) {
        if (store->items[index]->id == id) {
            return store->items[index];
        }
        index += 1;
    }
    return NULL;
}

Series *store_create(Store *store, int id, const char *name, const int *values,
                     size_t count) {
    if (store->len >= MAX_SERIES) {
        return NULL;
    }
    if (store->len == store->cap) {
        size_t next_cap = store->cap * 2;
        Series **grown = (Series **)realloc(store->items,
                                            sizeof(Series *) * next_cap);
        if (grown == NULL) {
            return NULL;
        }
        store->items = grown;
        store->cap = next_cap;
    }
    Series *series = (Series *)malloc(sizeof(Series));
    if (series == NULL) {
        return NULL;
    }
    series->id = id;
    snprintf(series->name, sizeof(series->name), "%s", name);
    series->values = (int *)malloc(sizeof(int) * count);
    if (series->values == NULL) {
        free(series);
        return NULL;
    }
    memcpy(series->values, values, sizeof(int) * count);
    series->len = count;
    series->cap = count;
    store->items[store->len] = series;
    store->len += 1;
    return series;
}

bool store_erase(Store *store, int id) {
    size_t index = 0;
    while (index < store->len) {
        if (store->items[index]->id == id) {
            series_free(store->items[index]);
            size_t move = index + 1;
            while (move < store->len) {
                store->items[move - 1] = store->items[move];
                move += 1;
            }
            store->len -= 1;
            return true;
        }
        index += 1;
    }
    return false;
}

Series *store_detach(Store *store, int id) {
    size_t index = 0;
    while (index < store->len) {
        if (store->items[index]->id == id) {
            Series *series = store->items[index];
            size_t move = index + 1;
            while (move < store->len) {
                store->items[move - 1] = store->items[move];
                move += 1;
            }
            store->len -= 1;
            return series;
        }
        index += 1;
    }
    return NULL;
}

bool store_restore(Store *store, Series *series) {
    if (series == NULL || store->len >= MAX_SERIES || store_find(store, series->id) != NULL) {
        return false;
    }
    if (store->len == store->cap) {
        size_t next_cap = store->cap * 2;
        Series **grown = (Series **)realloc(store->items,
                                            sizeof(Series *) * next_cap);
        if (grown == NULL) {
            return false;
        }
        store->items = grown;
        store->cap = next_cap;
    }
    store->items[store->len] = series;
    store->len += 1;
    return true;
}

size_t store_total_points(const Store *store) {
    size_t total = 0;
    size_t index = 0;
    while (index < store->len) {
        total += store->items[index]->len;
        index += 1;
    }
    return total;
}
