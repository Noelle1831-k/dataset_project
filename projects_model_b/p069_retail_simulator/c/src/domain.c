#include "common.h"

const char *st_code(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ERR ARG";
        case ST_SYNTAX: return "ERR SYNTAX";
        case ST_NOT_FOUND: return "ERR NOT_FOUND";
        case ST_EMPTY: return "ERR EMPTY";
        case ST_EXISTS: return "ERR EXISTS";
        case ST_CAPITAL: return "ERR CAPITAL";
        case ST_STATE: return "ERR STATE";
        case ST_HISTORY: return "ERR HISTORY";
        case ST_RANGE: return "ERR RANGE";
        case ST_LIMIT: return "ERR LIMIT";
        default: return "ERR ARG";
    }
}

int64_t dom_clamp(int64_t value, int64_t low, int64_t high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

int64_t dom_trunc_div(int64_t value, int64_t divisor) {
    if (value >= 0) {
        return value / divisor;
    }
    return -((-value) / divisor);
}

void dom_state_init(StoreState *state) {
    memset(state, 0, sizeof(*state));
    state->initialized = false;
}

void dom_clone_state(const StoreState *source, StoreState *target) {
    *target = *source;
}

int64_t dom_inventory(const StoreState *state) {
    int64_t total = 0;
    for (int index = 0; index < state->count; ++index) {
        const Product *item = &state->products[index];
        total += item->stock * item->cost;
    }
    return total;
}

int64_t dom_equity(const StoreState *state) {
    return state->capital + dom_inventory(state);
}

void dom_build_product(Product *item, const char *sku, int64_t price,
                       int64_t cost, int64_t stock) {
    memset(item, 0, sizeof(*item));
    strncpy(item->sku, sku, SKU_MAX);
    item->sku[SKU_MAX] = '\0';
    item->price = price;
    item->cost = cost;
    item->stock = stock;
}

StatusCode dom_validate_bounds(int64_t price, int64_t cost, int64_t stock) {
    if (price < 1 || price > PRICE_MAX || cost < 0 || cost > PRICE_MAX) {
        return ST_BAD_ARG;
    }
    if (stock < 0 || stock > STOCK_MAX) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}
