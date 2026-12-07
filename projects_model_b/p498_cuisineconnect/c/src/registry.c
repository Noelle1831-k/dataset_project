#include "common.h"

void reg_init(Registry *registry) { registry->dish_count = 0; registry->order_count = 0; }

static int dish_index(const Registry *registry, const char *did) {
    for (int index = 0; index < registry->dish_count; ++index) {
        if (strcmp(registry->dishes[index].did, did) == 0) return index;
    }
    return -1;
}

static int order_index(const Registry *registry, const char *oid) {
    for (int index = 0; index < registry->order_count; ++index) {
        if (strcmp(registry->orders[index].oid, oid) == 0) return index;
    }
    return -1;
}

int reg_add_dish(Registry *registry, const Dish *dish, char err[ERR_CAP]) {
    if (dish_index(registry, dish->did) >= 0) { strcpy(err, "DUP_ID"); return 0; }
    if (registry->dish_count >= DISH_CAP) { strcpy(err, "CAPACITY"); return 0; }
    registry->dishes[registry->dish_count++] = *dish;
    return 1;
}

int reg_add_order(Registry *registry, const Order *order, char err[ERR_CAP]) {
    if (order_index(registry, order->oid) >= 0) { strcpy(err, "DUP_ID"); return 0; }
    if (dish_index(registry, order->did) < 0) { strcpy(err, "NOT_FOUND"); return 0; }
    if (registry->order_count >= ORDER_CAP) { strcpy(err, "CAPACITY"); return 0; }
    registry->orders[registry->order_count++] = *order;
    return 1;
}

int reg_get_dish(Registry *registry, const char *did, Dish **out, char err[ERR_CAP]) {
    int index = dish_index(registry, did);
    if (index < 0) { strcpy(err, "NOT_FOUND"); return 0; }
    *out = &registry->dishes[index];
    return 1;
}

int reg_get_order(Registry *registry, const char *oid, Order **out, char err[ERR_CAP]) {
    int index = order_index(registry, oid);
    if (index < 0) { strcpy(err, "NOT_FOUND"); return 0; }
    *out = &registry->orders[index];
    return 1;
}

int reg_put_order(Registry *registry, const Order *order, char err[ERR_CAP]) {
    int index = order_index(registry, order->oid);
    if (index < 0) { strcpy(err, "NOT_FOUND"); return 0; }
    registry->orders[index] = *order;
    return 1;
}

void reg_state_save(const Registry *registry, RegistryState *state) {
    state->dish_count = registry->dish_count;
    state->order_count = registry->order_count;
    memcpy(state->dishes, registry->dishes, sizeof registry->dishes);
    memcpy(state->orders, registry->orders, sizeof registry->orders);
}

void reg_state_load(Registry *registry, const RegistryState *state) {
    registry->dish_count = state->dish_count;
    registry->order_count = state->order_count;
    memcpy(registry->dishes, state->dishes, sizeof state->dishes);
    memcpy(registry->orders, state->orders, sizeof state->orders);
}
