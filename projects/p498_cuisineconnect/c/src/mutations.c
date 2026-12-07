/* Create / customize / schedule / cancel state transitions with invariant checks. */

#include "app.h"

int add_restaurant(Store *store, History *history, int rid, const char *name, int capacity,
                   int prep) {
    if (find_restaurant(store, rid) != NULL) {
        err_set("DUP");
        return -1;
    }
    if (insert_restaurant(store, rid, name, capacity, prep) != 0) {
        return -1;
    }
    history_push(history, "RESTAURANT", rid, NULL);
    return 0;
}

int add_dish(Store *store, History *history, int did, int rid, const char *name, int price,
             int prep, const char *diet) {
    if (find_dish(store, did) != NULL) {
        err_set("DUP");
        return -1;
    }
    if (find_restaurant(store, rid) == NULL) {
        err_set("NOTFOUND");
        return -1;
    }
    if (insert_dish(store, did, rid, name, price, prep, diet) != 0) {
        return -1;
    }
    history_push(history, "DISH", did, NULL);
    return 0;
}

static int resolve_lines(Store *store, int rid, const int *dish_ids, const int *qtys,
                         int nlines) {
    int i = 0;
    int j = 0;
    if (nlines < 1) {
        err_set("SYNTAX");
        return -1;
    }
    if (nlines > MAX_LINES) {
        err_set("LIMIT");
        return -1;
    }
    while (i < nlines) {
        Dish *dish = NULL;
        j = 0;
        while (j < i) {
            if (dish_ids[j] == dish_ids[i]) {
                err_set("DUP");
                return -1;
            }
            j += 1;
        }
        dish = find_dish(store, dish_ids[i]);
        if (dish == NULL) {
            err_set("NOTFOUND");
            return -1;
        }
        if (dish->rid != rid) {
            err_set("ARG");
            return -1;
        }
        i += 1;
    }
    return 0;
}

static int assert_capacity(Store *store, int rid, int slot, int skip_oid) {
    Restaurant *restaurant = NULL;
    int load = 0;
    if (slot == -1) {
        return 0;
    }
    restaurant = find_restaurant(store, rid);
    if (restaurant == NULL) {
        err_set("NOTFOUND");
        return -1;
    }
    load = slot_load(store, rid, slot, skip_oid);
    if (load >= restaurant->capacity) {
        err_set("CAPACITY");
        return -1;
    }
    return 0;
}

int add_order(Store *store, History *history, int oid, int rid, int slot, const char *mode,
              const int *dish_ids, const int *qtys, int nlines) {
    Order *order = NULL;
    int i = 0;
    if (find_order(store, oid) != NULL) {
        err_set("DUP");
        return -1;
    }
    if (find_restaurant(store, rid) == NULL) {
        err_set("NOTFOUND");
        return -1;
    }
    if (check_mode(mode) != 0) {
        return -1;
    }
    if (resolve_lines(store, rid, dish_ids, qtys, nlines) != 0) {
        return -1;
    }
    if (assert_capacity(store, rid, slot, oid) != 0) {
        return -1;
    }
    if (insert_order(store, oid, rid, slot, mode) != 0) {
        return -1;
    }
    order = &store->orders[store->norder - 1];
    order->nlines = nlines;
    while (i < nlines) {
        order->lines[i].dish_id = dish_ids[i];
        order->lines[i].qty = qtys[i];
        i += 1;
    }
    copy_str(order->status, slot == -1 ? "NEW" : "SCHEDULED", CODE_CAP);
    history_push(history, "ORDER", oid, NULL);
    return 0;
}

int apply_custom(Store *store, History *history, int oid, const char *code) {
    Order *order = find_order(store, oid);
    int i = 0;
    if (order == NULL) {
        err_set("NOTFOUND");
        return -1;
    }
    if (strcmp(order->status, "CANCELED") == 0) {
        err_set("STATE");
        return -1;
    }
    if (custom_index(code) < 0) {
        err_set("ARG");
        return -1;
    }
    while (i < order->ncustoms) {
        if (strcmp(order->customs[i], code) == 0) {
            err_set("DUP");
            return -1;
        }
        i += 1;
    }
    if (order->ncustoms >= MAX_CUSTOMS) {
        err_set("LIMIT");
        return -1;
    }
    history_push(history, "CUSTOM", oid, order);
    copy_str(order->customs[order->ncustoms], code, CODE_CAP);
    order->ncustoms += 1;
    if (strcmp(order->status, "NEW") == 0) {
        copy_str(order->status, "CUSTOMIZED", CODE_CAP);
    }
    return 0;
}

int schedule_order(Store *store, History *history, int oid, int slot) {
    Order *order = find_order(store, oid);
    if (order == NULL) {
        err_set("NOTFOUND");
        return -1;
    }
    if (strcmp(order->status, "CANCELED") == 0) {
        err_set("STATE");
        return -1;
    }
    if (assert_capacity(store, order->rid, slot, oid) != 0) {
        return -1;
    }
    history_push(history, "SCHEDULE", oid, order);
    order->slot = slot;
    if (slot == -1) {
        if (strcmp(order->status, "SCHEDULED") == 0) {
            copy_str(order->status, "NEW", CODE_CAP);
        }
    } else {
        copy_str(order->status, "SCHEDULED", CODE_CAP);
    }
    return 0;
}

int cancel_order(Store *store, History *history, int oid) {
    Order *order = find_order(store, oid);
    if (order == NULL) {
        err_set("NOTFOUND");
        return -1;
    }
    if (strcmp(order->status, "CANCELED") == 0) {
        err_set("STATE");
        return -1;
    }
    history_push(history, "DEL", oid, order);
    copy_str(order->status, "CANCELED", CODE_CAP);
    return 0;
}
