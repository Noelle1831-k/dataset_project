#include "app.h"

const char *add_product(Store *store, History *history, const char *product_id,
                        const char *name, const char *category, long long cost,
                        long long price, long long stock) {
    if (!is_word(product_id) || !is_word(name) || !is_word(category)) {
        return "ERR_WORD";
    }
    if (find_product(store, product_id) >= 0) {
        return "ERR_DUPLICATE";
    }
    if (store->count >= store->capacity) {
        return "ERR_CAPACITY";
    }
    long long purchase = cost * stock;
    if (purchase > store->cash) {
        return "ERR_FUNDS";
    }
    record_snapshot(store, history);
    store->cash -= purchase;
    Product *product = &store->products[store->count];
    memset(product, 0, sizeof(Product));
    copy_word(product->id, sizeof(product->id), product_id);
    copy_word(product->name, sizeof(product->name), name);
    copy_word(product->category, sizeof(product->category), category);
    product->cost = cost;
    product->price = price;
    product->stock = stock;
    product->promo = 0;
    product->sold = 0;
    product->revenue = 0;
    store->count += 1;
    return NULL;
}

const char *update_product(Store *store, History *history,
                           const char *product_id, long long price,
                           long long stock, long long promo) {
    int index = find_product(store, product_id);
    if (index < 0) {
        return "ERR_NOT_FOUND";
    }
    Product *product = &store->products[index];
    long long extra = stock - product->stock;
    long long purchase = 0;
    if (extra > 0) {
        purchase = extra * product->cost;
        if (purchase > store->cash) {
            return "ERR_FUNDS";
        }
    }
    record_snapshot(store, history);
    store->cash -= purchase;
    product->price = price;
    product->stock = stock;
    product->promo = promo;
    return NULL;
}

const char *delete_product(Store *store, History *history,
                           const char *product_id) {
    int index = find_product(store, product_id);
    if (index < 0) {
        return "ERR_NOT_FOUND";
    }
    record_snapshot(store, history);
    int move = index;
    while (move + 1 < store->count) {
        store->products[move] = store->products[move + 1];
        move += 1;
    }
    store->count -= 1;
    return NULL;
}

void advance_days(Store *store, History *history, int days,
                  AdvanceSummary *summary) {
    record_snapshot(store, history);
    long long sold_total = 0;
    long long revenue_total = 0;
    long long fees_total = 0;
    int day = 1;
    while (day <= days) {
        int index = 0;
        while (index < store->count) {
            Product *product = &store->products[index];
            if (product->stock <= 0) {
                index += 1;
                continue;
            }
            long long eff = effective_price(product);
            long long demand = 2 + (product->cost * 10) / eff;
            demand += product->promo / 1000;
            demand += ((long long)day + (long long)index) % 3;
            long long sold = demand < product->stock ? demand : product->stock;
            long long revenue = eff * sold;
            product->stock -= sold;
            product->sold += sold;
            product->revenue += revenue;
            store->cash += revenue;
            sold_total += sold;
            revenue_total += revenue;
            index += 1;
        }
        store->cash -= store->fee;
        store->fees += store->fee;
        fees_total += store->fee;
        day += 1;
    }
    summary->sold = sold_total;
    summary->revenue = revenue_total;
    summary->fees = fees_total;
}
