#include "app.h"

void top_restaurant(Store *store, char *out, size_t cap) {
    Restaurant *best = NULL;
    int best_revenue = -1;
    for (int index = 0; index < store->restaurant_count; index += 1) {
        Restaurant *house = &store->restaurants[index];
        int total = 0;
        for (int scan = 0; scan < store->order_count; scan += 1) {
            if (strcmp(store->orders[scan].rid, house->rid) == 0) {
                total += store->orders[scan].total;
            }
        }
        if (total <= 0) {
            continue;
        }
        if (total > best_revenue ||
            (total == best_revenue && best != NULL && strcmp(house->rid, best->rid) < 0)) {
            best = house;
            best_revenue = total;
        }
    }
    if (best == NULL) {
        snprintf(out, cap, "%s", "-");
        return;
    }
    snprintf(out, cap, "%s", best->rid);
}

void top_dish(Store *store, char *out, size_t cap) {
    Dish *best = NULL;
    int best_qty = 0;
    for (int index = 0; index < store->dish_count; index += 1) {
        Dish *dish = &store->dishes[index];
        int units = 0;
        for (int scan = 0; scan < store->order_count; scan += 1) {
            if (strcmp(store->orders[scan].did, dish->did) == 0) {
                units += store->orders[scan].qty;
            }
        }
        if (units <= 0) {
            continue;
        }
        if (units > best_qty ||
            (units == best_qty && best != NULL && strcmp(dish->did, best->did) < 0)) {
            best = dish;
            best_qty = units;
        }
    }
    if (best == NULL) {
        snprintf(out, cap, "%s", "-");
        return;
    }
    snprintf(out, cap, "%s", best->did);
}

int stats_lines(Store *store, History *history, char (*lines)[MAX_LINE]) {
    int revenue = store_totals(store);
    int active = store->order_count;
    int average = 0;
    if (active > 0) {
        average = revenue / active;
    }
    char restaurant[32];
    char dish[32];
    top_restaurant(store, restaurant, sizeof(restaurant));
    top_dish(store, dish, sizeof(dish));
    snprintf(lines[0], MAX_LINE,
             "STATS orders=%d active=%d revenue=%d avg=%d top_restaurant=%s top_dish=%s actions=%d",
             store->orders_placed, active, revenue, average, restaurant, dish,
             history_size(history));
    snprintf(lines[1], MAX_LINE, "END 1");
    return 2;
}
