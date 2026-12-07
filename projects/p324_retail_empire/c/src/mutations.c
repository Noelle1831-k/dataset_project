#include "app.h"

int demand_for(const Product *product, int awareness) {
    long long fair = product->cost * 2;
    long long base = 0;
    long long scored = 0;
    if (fair < 1) {
        fair = 1;
    }
    if (product->price <= fair) {
        base = 8 + ((fair - product->price) * 20) / fair;
    } else {
        base = 8 - ((product->price - fair) * 8) / fair;
        if (base < 0) {
            base = 0;
        }
    }
    scored = (base * (long long)category_factor(product->category)) / 10;
    return (int)((scored * (long long)(100 + awareness)) / 100);
}

int apply_add(Store *store, int sku, const char *name, long long price,
              long long cost, int stock, const char *category, char *buf,
              size_t size, size_t *used, const char **err) {
    long long purchase = 0;
    Product *product = NULL;
    if (find_product(store, sku) != NULL) {
        *err = "ERR DUP_SKU";
        return 0;
    }
    if (stock > free_capacity(store)) {
        *err = "ERR CAPACITY";
        return 0;
    }
    if (store->product_count >= MAX_PRODUCTS) {
        *err = "ERR CAPACITY";
        return 0;
    }
    purchase = cost * (long long)stock;
    if (purchase > store->cash) {
        *err = "ERR NO_CASH";
        return 0;
    }
    store->cash -= purchase;
    product = &store->products[store->product_count];
    product_init(product, sku, name, price, cost, stock, category);
    store->product_count += 1;
    emit_line(buf, size, used, "OK ADD %d %d", sku, free_capacity(store));
    return 1;
}

int apply_price(Store *store, int sku, long long price, char *buf, size_t size,
                size_t *used, const char **err) {
    Product *product = find_product(store, sku);
    if (product == NULL) {
        *err = "ERR NO_SKU";
        return 0;
    }
    product->price = price;
    emit_line(buf, size, used, "OK PRICE %d %lld", sku, price);
    return 1;
}

int apply_buy(Store *store, int sku, int qty, char *buf, size_t size,
              size_t *used, const char **err) {
    Product *product = find_product(store, sku);
    long long purchase = 0;
    if (product == NULL) {
        *err = "ERR NO_SKU";
        return 0;
    }
    if (qty > free_capacity(store)) {
        *err = "ERR CAPACITY";
        return 0;
    }
    purchase = product->cost * (long long)qty;
    if (purchase > store->cash) {
        *err = "ERR NO_CASH";
        return 0;
    }
    store->cash -= purchase;
    product->stock += qty;
    emit_line(buf, size, used, "OK BUY %d %d %lld", sku, qty, store->cash);
    return 1;
}

int apply_market(Store *store, long long budget, char *buf, size_t size,
                 size_t *used, const char **err) {
    if (budget > store->cash) {
        *err = "ERR NO_CASH";
        return 0;
    }
    store->cash -= budget;
    store->marketing_spent += budget;
    store->awareness += (int)(budget / 100);
    if (store->awareness > 200) {
        store->awareness = 200;
    }
    emit_line(buf, size, used, "OK MARKET %lld %d", budget, store->awareness);
    return 1;
}

int apply_step(Store *store, char *buf, size_t size, size_t *used,
               const char **err) {
    int index = 0;
    long long units_total = 0;
    long long revenue_total = 0;
    long long overhead = 0;
    (void)err;
    for (index = 0; index < store->product_count; index += 1) {
        Product *product = &store->products[index];
        int demand = 0;
        int units = 0;
        long long revenue = 0;
        if (product->stock <= 0) {
            continue;
        }
        demand = demand_for(product, store->awareness);
        units = demand < product->stock ? demand : product->stock;
        if (units <= 0) {
            continue;
        }
        product->stock -= units;
        product->sold += units;
        revenue = product->price * (long long)units;
        product->revenue += revenue;
        units_total += units;
        revenue_total += revenue;
    }
    store->turn += 1;
    store->cash += revenue_total;
    overhead = 100 + store->capacity / 10 + store->turn * 5;
    store->cash -= overhead;
    store->overhead_paid += overhead;
    store->awareness = store->awareness * 4 / 5;
    emit_line(buf, size, used, "OK STEP %d %lld %lld %lld", store->turn,
              units_total, revenue_total, store->cash);
    return 1;
}
