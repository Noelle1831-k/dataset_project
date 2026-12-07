#include "common.h"

static int compare_products(const void *left_ptr, const void *right_ptr) {
    const Product *left = *(Product *const *)left_ptr;
    const Product *right = *(Product *const *)right_ptr;
    return strcmp(left->sku, right->sku);
}

void reg_attach(Registry *registry, StoreState *state) {
    registry->state = state;
}

int reg_count(const Registry *registry) {
    return registry->state->count;
}

Product *reg_get(Registry *registry, const char *sku, StatusCode *status) {
    for (int index = 0; index < registry->state->count; ++index) {
        Product *item = &registry->state->products[index];
        if (strcmp(item->sku, sku) == 0) {
            *status = ST_OK;
            return item;
        }
    }
    *status = ST_NOT_FOUND;
    return NULL;
}

Product *reg_add(Registry *registry, const char *sku, int64_t price,
                 int64_t cost, int64_t stock, StatusCode *status) {
    StatusCode found_status = ST_OK;
    if (reg_get(registry, sku, &found_status) != NULL) {
        *status = ST_EXISTS;
        return NULL;
    }
    if (registry->state->count >= MAX_PRODUCTS) {
        *status = ST_LIMIT;
        return NULL;
    }
    Product *item = &registry->state->products[registry->state->count];
    dom_build_product(item, sku, price, cost, stock);
    registry->state->count += 1;
    *status = ST_OK;
    return item;
}

int reg_sorted(Registry *registry, Product *items[], int capacity) {
    int count = registry->state->count;
    if (count > capacity) {
        count = capacity;
    }
    for (int index = 0; index < count; ++index) {
        items[index] = &registry->state->products[index];
    }
    qsort(items, (size_t)count, sizeof(Product *), compare_products);
    return count;
}

int64_t reg_inventory(const Registry *registry) {
    return dom_inventory(registry->state);
}
