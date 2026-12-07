#include "app.h"

const char *apply_stock(GameState *state, const char *sku_id, long long qty, long long unit_cost) {
    if (!state->ready) {
        return "STATE";
    }
    if (!valid_id(sku_id)) {
        return "ARG";
    }
    if (!in_range(qty, 1, MAX_QTY)) {
        return "ARG";
    }
    if (!in_range(unit_cost, 1, MAX_COST)) {
        return "ARG";
    }
    Sku *sku = find_sku(state, sku_id);
    long long used = used_capacity(state);
    if (used + qty > state->capacity) {
        return "CAPACITY";
    }
    long long total = qty * unit_cost;
    if (total > state->cash) {
        return "CASH";
    }
    if (sku == NULL) {
        sku = create_sku(state, sku_id);
        if (sku == NULL) {
            return "LIMIT";
        }
        sku->qty = qty;
        sku->cost = unit_cost;
    } else {
        long long old_qty = sku->qty;
        long long old_cost = sku->cost;
        sku->cost = (old_qty * old_cost + qty * unit_cost) / (old_qty + qty);
        sku->qty = old_qty + qty;
    }
    state->cash -= total;
    return NULL;
}

const char *apply_price(GameState *state, const char *sku_id, long long price) {
    if (!state->ready) {
        return "STATE";
    }
    if (!valid_id(sku_id)) {
        return "ARG";
    }
    if (!in_range(price, 1, MAX_PRICE)) {
        return "ARG";
    }
    Sku *sku = find_sku(state, sku_id);
    if (sku == NULL) {
        return "NO_SKU";
    }
    sku->price = price;
    return NULL;
}

const char *apply_staff(GameState *state, const char *emp_id, long long wage) {
    if (!state->ready) {
        return "STATE";
    }
    if (!valid_id(emp_id)) {
        return "ARG";
    }
    if (!in_range(wage, 0, MAX_WAGE)) {
        return "ARG";
    }
    if (wage == 0) {
        for (int i = 0; i < state->staff_len; ++i) {
            if (strcmp(state->staff[i].id, emp_id) == 0) {
                for (int j = i; j + 1 < state->staff_len; ++j) {
                    state->staff[j] = state->staff[j + 1];
                }
                state->staff_len -= 1;
                return NULL;
            }
        }
        return "NO_EMP";
    }
    for (int i = 0; i < state->staff_len; ++i) {
        if (strcmp(state->staff[i].id, emp_id) == 0) {
            state->staff[i].wage = wage;
            return NULL;
        }
    }
    if (state->staff_len >= MAX_STAFF) {
        return "LIMIT";
    }
    Staff *member = &state->staff[state->staff_len];
    state->staff_len += 1;
    strncpy(member->id, emp_id, 16);
    member->id[16] = '\0';
    member->wage = wage;
    return NULL;
}
