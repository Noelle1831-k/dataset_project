#include "common.h"

Store *reg_find(Registry *reg, const char *sid) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->stores[i].sid, sid) == 0) return &reg->stores[i];
    }
    return NULL;
}

StatusCode reg_add(Registry *reg, const Store *store) {
    if (reg_find(reg, store->sid) != NULL) return ST_EXISTS;
    if (reg->count >= MAX_STORES) return ST_CAPACITY;
    reg->stores[reg->count] = *store;
    reg->count += 1;
    return ST_OK;
}

bool reg_remove(Registry *reg, const char *sid) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->stores[i].sid, sid) == 0) {
            for (int j = i; j + 1 < reg->count; ++j) {
                reg->stores[j] = reg->stores[j + 1];
            }
            reg->count -= 1;
            return true;
        }
    }
    return false;
}

void reg_reset(Registry *reg) {
    reg->count = 0;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

static int compare_store_ptrs(const void *left_ptr, const void *right_ptr) {
    Store *const *left = (Store *const *)left_ptr;
    Store *const *right = (Store *const *)right_ptr;
    return strcmp((*left)->sid, (*right)->sid);
}

int reg_ordered(Registry *reg, Store **out, int cap) {
    int count = reg->count < cap ? reg->count : cap;
    for (int i = 0; i < count; ++i) out[i] = &reg->stores[i];
    qsort(out, (size_t)count, sizeof(Store *), compare_store_ptrs);
    return count;
}

Totals reg_totals(const Registry *reg) {
    Totals totals;
    memset(&totals, 0, sizeof(totals));
    totals.count = reg->count;
    for (int i = 0; i < reg->count; ++i) {
        const Store *store = &reg->stores[i];
        totals.net += dom_net_profit(store);
        totals.revenue += store->revenue;
        totals.units += store->units;
        totals.stock += dom_stock_units(store);
    }
    return totals;
}
