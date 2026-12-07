/* Deterministic multi-key ranking of dishes by revenue and volume. */

#include "app.h"

static int beats(RankRow *left, RankRow *right) {
    if (left->money != right->money) {
        return left->money > right->money;
    }
    if (left->units != right->units) {
        return left->units > right->units;
    }
    return left->dish_id < right->dish_id;
}

static void insert_rank(RankRow *rows, int *count, RankRow row) {
    int pos = *count;
    int j = 0;
    while (j < *count) {
        if (beats(&row, &rows[j])) {
            pos = j;
            break;
        }
        j += 1;
    }
    j = *count;
    while (j > pos) {
        rows[j] = rows[j - 1];
        j -= 1;
    }
    rows[pos] = row;
    *count += 1;
}

static int dish_slot(int *ids, int count, int dish_id) {
    int i = 0;
    while (i < count) {
        if (ids[i] == dish_id) {
            return i;
        }
        i += 1;
    }
    return -1;
}

void rank_report(Store *store, int rid, int k) {
    RankRow rows[MAX_DISH];
    int ids[MAX_DISH];
    int units[MAX_DISH];
    int money[MAX_DISH];
    int net[MAX_DISH];
    int count = 0;
    int rowcount = 0;
    int i = 0;
    int limit = 0;
    if (find_restaurant(store, rid) == NULL) {
        err_set("NOTFOUND");
        return;
    }
    if (k < 1) {
        err_set("ARG");
        return;
    }
    sorted_dish_ids(store, rid, ids, &count);
    dish_revenue(store, rid, units, money);
    while (i < count) {
        net[i] = 0;
        i += 1;
    }
    i = 0;
    while (i < store->norder) {
        Order *order = &store->orders[i];
        int l = 0;
        int total = 0;
        int gross = 0;
        i += 1;
        if (order->rid != rid || strcmp(order->status, "CANCELED") == 0) {
            continue;
        }
        total = order_subtotal(store, order);
        while (l < order->nlines) {
            Dish *dish = find_dish(store, order->lines[l].dish_id);
            if (dish != NULL) {
                gross += dish->price * order->lines[l].qty;
            }
            l += 1;
        }
        if (gross <= 0) {
            continue;
        }
        l = 0;
        while (l < order->nlines) {
            Dish *dish = find_dish(store, order->lines[l].dish_id);
            int slot = -1;
            if (dish != NULL) {
                slot = dish_slot(ids, count, dish->id);
            }
            if (slot >= 0) {
                net[slot] += (total * dish->price * order->lines[l].qty) / gross;
            }
            l += 1;
        }
    }
    i = 0;
    while (i < count) {
        RankRow row;
        row.dish_id = ids[i];
        row.units = units[i];
        row.money = net[i];
        insert_rank(rows, &rowcount, row);
        i += 1;
    }
    limit = k;
    if (limit > rowcount) {
        limit = rowcount;
    }
    printf("OK RANK %d %d\n", rid, limit);
    i = 0;
    while (i < limit) {
        Dish *dish = find_dish(store, rows[i].dish_id);
        if (dish != NULL) {
            printf("RANK %d %d %s %d %d\n", i + 1, dish->id, dish->name, rows[i].units,
                   rows[i].money);
        }
        i += 1;
    }
}
