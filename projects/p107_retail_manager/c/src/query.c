#include "app.h"

static int compare_id(const void *left, const void *right) {
    const Sku *a = *(const Sku * const *)left;
    const Sku *b = *(const Sku * const *)right;
    return strcmp(a->id, b->id);
}

void print_sku(const Sku *sku) {
    long long profit = sku->revenue - sku->cogs;
    printf("SKU %s qty=%lld cost=%lld price=%lld sold=%lld revenue=%lld profit=%lld\n",
           sku->id, sku->qty, sku->cost, sku->price, sku->sold, sku->revenue, profit);
}

void print_state(const GameState *state) {
    const char *status = "OK";
    if (state->cash < 0) {
        status = "BANKRUPT";
    }
    printf("STATE day=%lld cash=%lld capacity=%lld used=%lld rep=%lld staff=%d status=%s\n",
           state->day, state->cash, state->capacity, used_capacity(state),
           state->reputation, state->staff_len, status);
}

void print_sku_list(const GameState *state) {
    const Sku *rows[MAX_SKUS];
    for (int i = 0; i < state->sku_count; ++i) {
        rows[i] = &state->skus[i];
    }
    qsort(rows, (size_t)state->sku_count, sizeof(const Sku *), compare_id);
    printf("LIST %d\n", state->sku_count);
    for (int i = 0; i < state->sku_count; ++i) {
        print_sku(rows[i]);
    }
}

bool print_query(const GameState *state, const char *sku_id) {
    for (int i = 0; i < state->sku_count; ++i) {
        if (strcmp(state->skus[i].id, sku_id) == 0) {
            print_sku(&state->skus[i]);
            return true;
        }
    }
    return false;
}
