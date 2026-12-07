#include "app.h"

static int compare_prices(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

static long long median_price(const Store *store) {
    if (store->count <= 0) {
        return 0;
    }
    long long prices[MAX_PRODUCTS];
    int index = 0;
    while (index < store->count) {
        prices[index] = store->products[index].price;
        index += 1;
    }
    qsort(prices, (size_t)store->count, sizeof(long long), compare_prices);
    int middle = store->count / 2;
    if (store->count % 2 == 1) {
        return prices[middle];
    }
    long long a = prices[middle - 1];
    long long b = prices[middle];
    return (a + b) / 2;
}

void build_stats(const Store *store, char *out, size_t capacity) {
    long long total_stock = 0;
    long long total_sold = 0;
    long long total_revenue = 0;
    long long total_profit = 0;
    long long total_price = 0;
    int index = 0;
    while (index < store->count) {
        const Product *product = &store->products[index];
        total_stock += product->stock;
        total_sold += product->sold;
        total_revenue += product->revenue;
        total_profit += product_profit(product);
        total_price += product->price;
        index += 1;
    }
    long long mean = 0;
    if (store->count > 0) {
        mean = total_price / store->count;
    }
    RankedProduct best[MAX_PRODUCTS];
    int ranked = top_products(store, 1, "*", best, MAX_PRODUCTS);
    const char *top = ranked > 0 ? best[0].product.id : "-";
    snprintf(out, capacity,
             "STATS products=%d stock=%lld sold=%lld revenue=%lld "
             "profit=%lld cash=%lld fees=%lld mean_price=%lld "
             "median_price=%lld top=%s",
             store->count, total_stock, total_sold, total_revenue,
             total_profit, store->cash, store->fees, mean,
             median_price(store), top);
}
