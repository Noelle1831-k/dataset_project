#include "app.h"

static long long rank_profit(const Product *product) {
    return product->revenue - product->cost * product->sold;
}

static int compare_ranked(const void *left, const void *right) {
    const RankedProduct *a = (const RankedProduct *)left;
    const RankedProduct *b = (const RankedProduct *)right;
    if (a->profit != b->profit) {
        return a->profit > b->profit ? -1 : 1;
    }
    if (a->product.sold != b->product.sold) {
        return a->product.sold > b->product.sold ? -1 : 1;
    }
    return strcmp(a->product.id, b->product.id);
}

int top_products(const Store *store, int limit, const char *category,
                 RankedProduct *out, int capacity) {
    RankedProduct candidates[MAX_PRODUCTS];
    int count = 0;
    int index = 0;
    while (index < store->count) {
        const Product *product = &store->products[index];
        index += 1;
        if (strcmp(category, "*") != 0 && strcmp(product->category, category) != 0) {
            continue;
        }
        if (count >= MAX_PRODUCTS) {
            break;
        }
        candidates[count].product = *product;
        candidates[count].profit = rank_profit(product);
        count += 1;
    }
    qsort(candidates, (size_t)count, sizeof(RankedProduct), compare_ranked);
    int size = 0;
    while (size < count && size < limit && size < capacity) {
        out[size] = candidates[size];
        size += 1;
    }
    return size;
}
