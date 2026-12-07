#include "common.h"

Product *reg_find(StoreState *state, const char *sku) {
    int index = 0;
    while (index < state->product_count) {
        if (strcmp(state->products[index].sku, sku) == 0) {
            return &state->products[index];
        }
        index += 1;
    }
    return NULL;
}

const Product *reg_find_const(const StoreState *state, const char *sku) {
    int index = 0;
    while (index < state->product_count) {
        if (strcmp(state->products[index].sku, sku) == 0) {
            return &state->products[index];
        }
        index += 1;
    }
    return NULL;
}

Product *reg_restock(StoreState *state, const char *sku, int64_t qty, int64_t cost, int64_t price) {
    Product *product = reg_find(state, sku);
    if (product == NULL) {
        if (state->product_count >= MAX_PRODUCTS) {
            return NULL;
        }
        product = &state->products[state->product_count];
        snprintf(product->sku, sizeof(product->sku), "%s", sku);
        product->qty = 0;
        state->product_count += 1;
    }
    product->qty += qty;
    product->cost = cost;
    product->price = price;
    return product;
}

int64_t reg_total_stock(const StoreState *state) {
    int64_t total = 0;
    int index = 0;
    while (index < state->product_count) {
        total += state->products[index].qty;
        index += 1;
    }
    return total;
}

void reg_sorted(const StoreState *state, Product *out, int *count) {
    int used = 0;
    int index = 0;
    while (index < state->product_count) {
        int spot = used;
        while (spot > 0 && strcmp(out[spot - 1].sku, state->products[index].sku) > 0) {
            out[spot] = out[spot - 1];
            spot -= 1;
        }
        out[spot] = state->products[index];
        used += 1;
        index += 1;
    }
    *count = used;
}

void reg_set_qty(StoreState *state, const char *sku, int64_t qty) {
    Product *product = reg_find(state, sku);
    if (product != NULL) {
        product->qty = qty;
    }
}

int64_t reg_sold_get(const StoreState *state, const char *sku) {
    int index = 0;
    while (index < state->sold_count) {
        if (strcmp(state->sold[index].sku, sku) == 0) {
            return state->sold[index].units;
        }
        index += 1;
    }
    return 0;
}

void reg_sold_add(StoreState *state, const char *sku, int64_t units) {
    int index = 0;
    while (index < state->sold_count) {
        if (strcmp(state->sold[index].sku, sku) == 0) {
            state->sold[index].units += units;
            return;
        }
        index += 1;
    }
    if (state->sold_count < MAX_PRODUCTS) {
        snprintf(state->sold[state->sold_count].sku, MAX_SKU, "%s", sku);
        state->sold[state->sold_count].units = units;
        state->sold_count += 1;
    }
}
