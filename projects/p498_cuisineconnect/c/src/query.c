/* Filtering, range scans and listing renderers for menus and order books. */

#include "app.h"

static void sort_ids(int *ids, int count) {
    int i = 0;
    int j = 0;
    while (i < count) {
        int value = ids[i];
        int pos = i;
        j = 0;
        while (j < i) {
            if (value < ids[j]) {
                pos = j;
                break;
            }
            j += 1;
        }
        j = i;
        while (j > pos) {
            ids[j] = ids[j - 1];
            j -= 1;
        }
        ids[pos] = value;
        i += 1;
    }
}

static int order_before(Order *left, Order *right) {
    int lu = left->slot < 0 ? 1 : 0;
    int ru = right->slot < 0 ? 1 : 0;
    int ls = 0;
    int rs = 0;
    if (lu != ru) {
        return lu < ru;
    }
    ls = left->slot < 0 ? 0 : left->slot;
    rs = right->slot < 0 ? 0 : right->slot;
    if (ls != rs) {
        return ls < rs;
    }
    return left->id < right->id;
}

void menu_report(Store *store, int rid) {
    int ids[MAX_DISH];
    int count = 0;
    int i = 0;
    if (find_restaurant(store, rid) == NULL) {
        err_set("NOTFOUND");
        return;
    }
    sorted_dish_ids(store, rid, ids, &count);
    sort_ids(ids, count);
    printf("OK MENU %d %d\n", rid, count);
    while (i < count) {
        Dish *dish = find_dish(store, ids[i]);
        if (dish != NULL) {
            printf("DISH %d %d %s %d %d %s\n", dish->id, dish->rid, dish->name,
                   dish->price, dish->prep, dish->diet);
        }
        i += 1;
    }
}

void orders_report(Store *store, int rid, const char *status) {
    Order *refs[MAX_ORDER];
    int count = 0;
    int i = 0;
    int j = 0;
    if (find_restaurant(store, rid) == NULL) {
        err_set("NOTFOUND");
        return;
    }
    while (i < store->norder) {
        Order *order = &store->orders[i];
        i += 1;
        if (order->rid != rid) {
            continue;
        }
        if (strcmp(status, "ALL") != 0 && strcmp(order->status, status) != 0) {
            continue;
        }
        refs[count] = order;
        count += 1;
    }
    i = 1;
    while (i < count) {
        Order *value = refs[i];
        int pos = i;
        j = 0;
        while (j < i) {
            if (order_before(value, refs[j])) {
                pos = j;
                break;
            }
            j += 1;
        }
        j = i;
        while (j > pos) {
            refs[j] = refs[j - 1];
            j -= 1;
        }
        refs[pos] = value;
        i += 1;
    }
    printf("OK ORDERS %d %d\n", rid, count);
    i = 0;
    while (i < count) {
        Order *order = refs[i];
        int c = 0;
        printf("ORDER %d %d %s %s %d %d %d %d %d ", order->id, order->slot, order->mode,
               order->status, order_units(order), order_subtotal(store, order),
               order_fee(store, order), order_total(store, order), order_prep(store, order));
        if (order->ncustoms == 0) {
            printf("-\n");
        } else {
            while (c < order->ncustoms) {
                if (c > 0) {
                    printf(",");
                }
                printf("%s", order->customs[c]);
                c += 1;
            }
            printf("\n");
        }
        i += 1;
    }
}
