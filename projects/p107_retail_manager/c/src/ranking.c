#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Sku *a = *(const Sku * const *)left;
    const Sku *b = *(const Sku * const *)right;
    long long profit_a = a->revenue - a->cogs;
    long long profit_b = b->revenue - b->cogs;
    if (profit_a != profit_b) {
        return profit_a > profit_b ? -1 : 1;
    }
    if (a->revenue != b->revenue) {
        return a->revenue > b->revenue ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void print_rank(const GameState *state, long long k) {
    const Sku *rows[MAX_SKUS];
    for (int i = 0; i < state->sku_count; ++i) {
        rows[i] = &state->skus[i];
    }
    qsort(rows, (size_t)state->sku_count, sizeof(const Sku *), compare_rank);
    long long limit = k;
    if (limit > state->sku_count) {
        limit = state->sku_count;
    }
    for (long long index = 0; index < limit; ++index) {
        const Sku *sku = rows[index];
        long long profit = sku->revenue - sku->cogs;
        printf("RANK %lld %s profit=%lld revenue=%lld sold=%lld\n",
               index + 1, sku->id, profit, sku->revenue, sku->sold);
    }
}
