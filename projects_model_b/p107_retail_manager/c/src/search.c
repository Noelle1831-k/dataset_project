#include "common.h"

bool srch_row_before(const SearchRow *left, const SearchRow *right, const char *sort_key, const char *order) {
    if (strcmp(sort_key, "sku") == 0) {
        int compare = strcmp(left->sku, right->sku);
        if (compare == 0) {
            return false;
        }
        return strcmp(order, "desc") == 0 ? compare > 0 : compare < 0;
    }
    int64_t a = 0;
    int64_t b = 0;
    if (strcmp(sort_key, "price") == 0) {
        a = left->price;
        b = right->price;
    } else if (strcmp(sort_key, "stock") == 0) {
        a = left->stock;
        b = right->stock;
    } else if (strcmp(sort_key, "sold") == 0) {
        a = left->sold;
        b = right->sold;
    }
    if (strcmp(order, "desc") == 0) {
        a = -a;
        b = -b;
    }
    if (a != b) {
        return a < b;
    }
    return strcmp(left->sku, right->sku) < 0;
}

int srch_scan(const StoreState *state, int64_t min_price, int64_t max_price, const char *sort_key, const char *order, int64_t limit, SearchRow *rows, int64_t *count, int *shown) {
    int used = 0;
    int index = 0;
    while (index < state->product_count) {
        const Product *product = &state->products[index];
        if (product->price >= min_price && product->price <= max_price) {
            snprintf(rows[used].sku, MAX_SKU, "%s", product->sku);
            rows[used].price = product->price;
            rows[used].stock = product->qty;
            rows[used].sold = reg_sold_get(state, product->sku);
            used += 1;
        }
        index += 1;
    }
    *count = used;
    index = 1;
    while (index < used) {
        SearchRow current = rows[index];
        int spot = index;
        while (spot > 0 && srch_row_before(&current, &rows[spot - 1], sort_key, order)) {
            rows[spot] = rows[spot - 1];
            spot -= 1;
        }
        rows[spot] = current;
        index += 1;
    }
    *shown = used;
    if ((int64_t)used > limit) {
        *shown = (int)limit;
    }
    return ST_OK;
}
