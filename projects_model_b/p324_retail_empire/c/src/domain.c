#include "common.h"

void dom_make_store(Store *store, const char *sid, const char *region, int64_t cash) {
    memset(store, 0, sizeof(*store));
    snprintf(store->sid, sizeof(store->sid), "%s", sid);
    snprintf(store->region, sizeof(store->region), "%s", region);
    store->initial_cash = cash;
    store->cash = cash;
}

Sku *dom_find_sku(Store *store, const char *name) {
    for (int i = 0; i < store->item_count; ++i) {
        if (strcmp(store->items[i].name, name) == 0) return &store->items[i];
    }
    return NULL;
}

void dom_add_stock(Store *store, const char *name, int64_t qty, int64_t unit_cost) {
    Sku *item = dom_find_sku(store, name);
    if (item == NULL) {
        item = &store->items[store->item_count];
        snprintf(item->name, sizeof(item->name), "%s", name);
        item->qty = qty;
        item->avg_cost = unit_cost;
        item->price = 0;
        store->item_count += 1;
    } else {
        int64_t total_qty = item->qty + qty;
        item->avg_cost = (item->qty * item->avg_cost + qty * unit_cost) / total_qty;
        item->qty = total_qty;
    }
    store->cash -= qty * unit_cost;
}

int64_t dom_inventory_value(const Store *store) {
    int64_t total = 0;
    for (int i = 0; i < store->item_count; ++i) {
        total += store->items[i].qty * store->items[i].avg_cost;
    }
    return total;
}

int64_t dom_stock_units(const Store *store) {
    int64_t total = 0;
    for (int i = 0; i < store->item_count; ++i) total += store->items[i].qty;
    return total;
}

int64_t dom_net_profit(const Store *store) {
    return store->cash + dom_inventory_value(store) - store->initial_cash;
}

int64_t dom_demand_for(const Sku *item) {
    int64_t reference = item->avg_cost * 5 / 2;
    int64_t band = reference / 4;
    if (band < 1) band = 1;
    int64_t adjust;
    if (item->price <= reference) {
        adjust = (reference - item->price) / band;
    } else {
        adjust = -((item->price - reference) / band);
    }
    int64_t demand = 3 + adjust;
    if (demand < 1) demand = 1;
    if (demand > 20) demand = 20;
    return demand;
}

static int compare_sku_ptrs(const void *left_ptr, const void *right_ptr) {
    Sku *const *left = (Sku *const *)left_ptr;
    Sku *const *right = (Sku *const *)right_ptr;
    return strcmp((*left)->name, (*right)->name);
}

void dom_sell_day(Store *store, int64_t *revenue, int64_t *units) {
    Sku *order[MAX_SKUS];
    int count = store->item_count;
    *revenue = 0;
    *units = 0;
    for (int i = 0; i < count; ++i) order[i] = &store->items[i];
    qsort(order, (size_t)count, sizeof(Sku *), compare_sku_ptrs);
    for (int i = 0; i < count; ++i) {
        Sku *item = order[i];
        if (item->price <= 0 || item->qty <= 0) continue;
        int64_t demand = dom_demand_for(item) + store->lift_bps / 250;
        if (demand < 1) demand = 1;
        if (demand > 20) demand = 20;
        int64_t sold = item->qty < demand ? item->qty : demand;
        item->qty -= sold;
        *revenue += sold * item->price;
        *units += sold;
    }
    store->cash += *revenue;
    store->revenue += *revenue;
    store->units += *units;
}
