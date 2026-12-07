/* Entity containers, lookup indexes and the integer pricing model. */

#include "app.h"

const char *CUSTOM_NAMES[4] = {"EXTRA", "LESS", "SPICY", "NOSALT"};
const int CUSTOM_CENTS[4] = {120, -80, 60, 0};
const int CUSTOM_PREP[4] = {4, -2, 1, 0};

int custom_index(const char *code) {
    int i = 0;
    while (i < 4) {
        if (strcmp(code, CUSTOM_NAMES[i]) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int check_diet(const char *diet) {
    static const char *const diets[5] = {"VEG", "VEGAN", "GF", "HALAL", "NONE"};
    return check_enum(diet, diets, 5);
}

int check_mode(const char *mode) {
    static const char *const modes[2] = {"DELIVERY", "PICKUP"};
    return check_enum(mode, modes, 2);
}

Restaurant *find_restaurant(Store *store, int rid) {
    int i = 0;
    while (i < store->nrest) {
        if (store->restaurants[i].id == rid) {
            return &store->restaurants[i];
        }
        i += 1;
    }
    return NULL;
}

Dish *find_dish(Store *store, int did) {
    int i = 0;
    while (i < store->ndish) {
        if (store->dishes[i].id == did) {
            return &store->dishes[i];
        }
        i += 1;
    }
    return NULL;
}

Order *find_order(Store *store, int oid) {
    int i = 0;
    while (i < store->norder) {
        if (store->orders[i].id == oid) {
            return &store->orders[i];
        }
        i += 1;
    }
    return NULL;
}

int insert_restaurant(Store *store, int rid, const char *name, int capacity, int prep) {
    Restaurant *restaurant = NULL;
    if (store->nrest >= MAX_REST) {
        err_set("LIMIT");
        return -1;
    }
    restaurant = &store->restaurants[store->nrest];
    restaurant->id = rid;
    copy_str(restaurant->name, name, NAME_CAP);
    restaurant->capacity = capacity;
    restaurant->prep = prep;
    store->nrest += 1;
    return 0;
}

int insert_dish(Store *store, int did, int rid, const char *name, int price, int prep,
                const char *diet) {
    Dish *dish = NULL;
    if (store->ndish >= MAX_DISH) {
        err_set("LIMIT");
        return -1;
    }
    dish = &store->dishes[store->ndish];
    dish->id = did;
    dish->rid = rid;
    copy_str(dish->name, name, NAME_CAP);
    dish->price = price;
    dish->prep = prep;
    copy_str(dish->diet, diet, CODE_CAP);
    store->ndish += 1;
    return 0;
}

int insert_order(Store *store, int oid, int rid, int slot, const char *mode) {
    Order *order = NULL;
    if (store->norder >= MAX_ORDER) {
        err_set("LIMIT");
        return -1;
    }
    order = &store->orders[store->norder];
    order->id = oid;
    order->rid = rid;
    order->slot = slot;
    copy_str(order->mode, mode, CODE_CAP);
    order->nlines = 0;
    order->ncustoms = 0;
    copy_str(order->status, "NEW", CODE_CAP);
    store->norder += 1;
    return 0;
}

void remove_restaurant(Store *store, int rid) {
    int i = 0;
    while (i < store->nrest) {
        if (store->restaurants[i].id == rid) {
            store->restaurants[i] = store->restaurants[store->nrest - 1];
            store->nrest -= 1;
            return;
        }
        i += 1;
    }
}

void remove_dish(Store *store, int did) {
    int i = 0;
    while (i < store->ndish) {
        if (store->dishes[i].id == did) {
            store->dishes[i] = store->dishes[store->ndish - 1];
            store->ndish -= 1;
            return;
        }
        i += 1;
    }
}

void remove_order(Store *store, int oid) {
    int i = 0;
    while (i < store->norder) {
        if (store->orders[i].id == oid) {
            store->orders[i] = store->orders[store->norder - 1];
            store->norder -= 1;
            return;
        }
        i += 1;
    }
}

int slot_load(Store *store, int rid, int slot, int skip_oid) {
    int load = 0;
    int i = 0;
    while (i < store->norder) {
        Order *order = &store->orders[i];
        i += 1;
        if (order->id == skip_oid) {
            continue;
        }
        if (order->rid != rid || order->slot != slot) {
            continue;
        }
        if (strcmp(order->status, "CANCELED") == 0) {
            continue;
        }
        load += 1;
    }
    return load;
}

void sorted_dish_ids(Store *store, int rid, int *ids, int *count) {
    int i = 0;
    int total = 0;
    while (i < store->ndish) {
        if (store->dishes[i].rid == rid) {
            ids[total] = store->dishes[i].id;
            total += 1;
        }
        i += 1;
    }
    *count = total;
}

void dish_revenue(Store *store, int rid, int *units, int *money) {
    int i = 0;
    int d = 0;
    int total = 0;
    int ids[MAX_DISH];
    sorted_dish_ids(store, rid, ids, &total);
    while (d < total) {
        units[d] = 0;
        money[d] = 0;
        d += 1;
    }
    while (i < store->norder) {
        Order *order = &store->orders[i];
        int l = 0;
        i += 1;
        if (order->rid != rid || strcmp(order->status, "CANCELED") == 0) {
            continue;
        }
        while (l < order->nlines) {
            int k = 0;
            int did = order->lines[l].dish_id;
            int found = -1;
            while (k < total) {
                if (ids[k] == did) {
                    found = k;
                    break;
                }
                k += 1;
            }
            if (found >= 0) {
                units[found] += order->lines[l].qty;
            }
            l += 1;
        }
    }
}

int order_units(const Order *order) {
    int total = 0;
    int i = 0;
    while (i < order->nlines) {
        total += order->lines[i].qty;
        i += 1;
    }
    return total;
}

int custom_cents(const Order *order) {
    int cents = 0;
    int i = 0;
    while (i < order->ncustoms) {
        int idx = custom_index(order->customs[i]);
        cents += CUSTOM_CENTS[idx];
        i += 1;
    }
    return cents;
}

int custom_prep_sum(const Order *order) {
    int delta = 0;
    int i = 0;
    while (i < order->ncustoms) {
        int idx = custom_index(order->customs[i]);
        delta += CUSTOM_PREP[idx];
        i += 1;
    }
    return delta;
}

int order_subtotal(Store *store, const Order *order) {
    int base = 0;
    int value = 0;
    int i = 0;
    while (i < order->nlines) {
        Dish *dish = find_dish(store, order->lines[i].dish_id);
        if (dish == NULL) {
            return 0;
        }
        base += dish->price * order->lines[i].qty;
        i += 1;
    }
    value = base + custom_cents(order) * order_units(order);
    if (value < 0) {
        return 0;
    }
    return value;
}

int order_fee(Store *store, const Order *order) {
    if (strcmp(order->mode, "PICKUP") == 0) {
        return 0;
    }
    return (order_subtotal(store, order) * FEE_NUM) / FEE_DEN;
}

int order_total(Store *store, const Order *order) {
    return order_subtotal(store, order) + order_fee(store, order);
}

int order_prep(Store *store, const Order *order) {
    int worst = 0;
    int value = 0;
    int i = 0;
    while (i < order->nlines) {
        Dish *dish = find_dish(store, order->lines[i].dish_id);
        if (dish != NULL && dish->prep > worst) {
            worst = dish->prep;
        }
        i += 1;
    }
    value = worst + custom_prep_sum(order);
    if (value < PREP_FLOOR) {
        return PREP_FLOOR;
    }
    return value;
}
