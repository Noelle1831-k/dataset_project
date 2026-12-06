#include "app.h"

void store_init(Store *store) {
    store->restaurant_count = 0;
    store->dish_count = 0;
    store->user_count = 0;
    store->order_count = 0;
    store->orders_placed = 0;
    store->orders_cancelled = 0;
}

Restaurant *store_restaurant(Store *store, const char *rid) {
    for (int index = 0; index < store->restaurant_count; index += 1) {
        if (strcmp(store->restaurants[index].rid, rid) == 0) {
            return &store->restaurants[index];
        }
    }
    return NULL;
}

Dish *store_dish(Store *store, const char *did) {
    for (int index = 0; index < store->dish_count; index += 1) {
        if (strcmp(store->dishes[index].did, did) == 0) {
            return &store->dishes[index];
        }
    }
    return NULL;
}

User *store_user(Store *store, const char *uid) {
    for (int index = 0; index < store->user_count; index += 1) {
        if (strcmp(store->users[index].uid, uid) == 0) {
            return &store->users[index];
        }
    }
    return NULL;
}

Order *store_order(Store *store, const char *oid) {
    for (int index = 0; index < store->order_count; index += 1) {
        if (strcmp(store->orders[index].oid, oid) == 0) {
            return &store->orders[index];
        }
    }
    return NULL;
}

int store_active_at(Store *store, const char *rid) {
    int count = 0;
    for (int index = 0; index < store->order_count; index += 1) {
        if (strcmp(store->orders[index].rid, rid) == 0) {
            count += 1;
        }
    }
    return count;
}

int store_orders_of_dish(Store *store, const char *did) {
    int count = 0;
    for (int index = 0; index < store->order_count; index += 1) {
        if (strcmp(store->orders[index].did, did) == 0) {
            count += 1;
        }
    }
    return count;
}

int store_orders_of_user(Store *store, const char *uid) {
    int count = 0;
    for (int index = 0; index < store->order_count; index += 1) {
        if (strcmp(store->orders[index].uid, uid) == 0) {
            count += 1;
        }
    }
    return count;
}

bool store_drop_order(Store *store, const char *oid) {
    for (int index = 0; index < store->order_count; index += 1) {
        if (strcmp(store->orders[index].oid, oid) == 0) {
            for (int scan = index; scan + 1 < store->order_count; scan += 1) {
                store->orders[scan] = store->orders[scan + 1];
            }
            store->order_count -= 1;
            return true;
        }
    }
    return false;
}

int store_totals(Store *store) {
    int revenue = 0;
    for (int index = 0; index < store->order_count; index += 1) {
        revenue += store->orders[index].total;
    }
    return revenue;
}
