#include "common.h"

bool dom_validate_sku(const char *sku) {
    size_t length;
    size_t index;
    if (sku == NULL) {
        return false;
    }
    length = strlen(sku);
    if (length < 1 || length > SKU_MAX) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        unsigned char ch = (unsigned char)sku[index];
        if (!(isalnum(ch) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

StatusCode dom_build_item(const char *sku, int64_t price, int64_t cost,
                          int64_t reorder, DomItem *item) {
    if (!dom_validate_sku(sku) || price < 0 || cost < 0 || reorder < 0) {
        return ST_BAD_ARG;
    }
    memset(item, 0, sizeof(*item));
    strcpy(item->sku, sku);
    item->price = price;
    item->unit_cost = cost;
    item->reorder = reorder;
    return ST_OK;
}

int64_t dom_value(const DomItem *item) {
    return item->stock * item->unit_cost;
}

const char *dom_stock_status(const DomItem *item) {
    if (item->stock == 0) {
        return "OUT";
    }
    if (item->stock <= item->reorder) {
        return "LOW";
    }
    return "OK";
}

int64_t dom_weighted_cost(int64_t stock, int64_t old_cost, int64_t qty,
                          int64_t incoming_cost) {
    int64_t total_units = stock + qty;
    if (total_units == 0) {
        return 0;
    }
    return (stock * old_cost + qty * incoming_cost) / total_units;
}
