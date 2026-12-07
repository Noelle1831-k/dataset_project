#include "app.h"

static int compare_rank(const void *left_value, const void *right_value) {
    const Product *left = (const Product *)left_value;
    const Product *right = (const Product *)right_value;
    long long left_margin = margin_bp(left->revenue, left->cost);
    long long right_margin = margin_bp(right->revenue, right->cost);
    if (left_margin != right_margin) {
        return left_margin > right_margin ? -1 : 1;
    }
    long long left_profit = left->revenue - left->cost;
    long long right_profit = right->revenue - right->cost;
    if (left_profit != right_profit) {
        return left_profit > right_profit ? -1 : 1;
    }
    return strcmp(left->pid, right->pid);
}

Product *order_products(const Store *store, const char *category, size_t *out_count) {
    Product *items = collect_products(store, category, out_count);
    if (items != NULL && *out_count > 1) {
        qsort(items, *out_count, sizeof(Product), compare_rank);
    }
    return items;
}

void rank_lines(const Store *store, const char *category, long long limit, FILE *out) {
    size_t count = 0;
    Product *items = order_products(store, category, &count);
    size_t wanted = count;
    if (limit < (long long)count) {
        wanted = (size_t)limit;
    }
    fprintf(out, "OK RANK %zu\n", wanted);
    for (size_t index = 0; index < wanted; index += 1) {
        long long rank_profit = items[index].revenue - items[index].cost;
        fprintf(out, "RANK %zu %s %lld %lld\n", index + 1, items[index].pid,
                margin_bp(items[index].revenue, items[index].cost), rank_profit);
    }
    free(items);
}
