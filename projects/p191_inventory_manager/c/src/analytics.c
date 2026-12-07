#include "app.h"

long long total_of(const State *state, int field) {
    long long sum = 0;
    int i;
    for (i = 0; i < state->sku_count; ++i) {
        const Sku *sku = &state->skus[i];
        if (field == 0) {
            sum += sku->revenue;
        } else if (field == 1) {
            sum += sku->sold;
        } else if (field == 2) {
            sum += sku->demand;
        } else {
            sum += sku->stockouts;
        }
    }
    return sum;
}

static int compare_values(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    return (a > b) - (a < b);
}

long long median_cost(const State *state) {
    long long values[MAX_SKUS];
    int count = 0;
    int i;
    for (i = 0; i < state->sku_count; ++i) {
        if (state->skus[i].on_hand > 0) {
            values[count] = state->skus[i].avg_cost;
            count += 1;
        }
    }
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(values[0]), compare_values);
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

void cmd_stats(State *state, const char tokens[][TOKEN_LEN], int count, char *out) {
    long long revenue = 0;
    long long sold = 0;
    long long demand = 0;
    long long stockouts = 0;
    long long onhand = 0;
    long long base = 0;
    long long stock_bps = 0;
    long long turn_bps = 0;
    long long score = 0;
    (void)tokens;
    if (count != 1) {
        strcpy(out, ERR_ARGS);
        return;
    }
    if (!state->ready) {
        strcpy(out, ERR_STATE);
        return;
    }
    revenue = total_of(state, 0);
    sold = total_of(state, 1);
    demand = total_of(state, 2);
    stockouts = total_of(state, 3);
    onhand = total_onhand(state);
    base = state->cogs > 0 ? state->cogs : 1;
    stock_bps = stockouts * 10000 / (demand > 0 ? demand : 1);
    turn_bps = sold * 10000 / (onhand > 0 ? onhand : 1);
    score = revenue * 10000 / base - state->holding * 10000 / base;
    snprintf(out, OUT_SIZE,
             "STATS skus=%d onhand=%lld cash=%lld revenue=%lld cogs=%lld holding=%lld "
             "sold=%lld stockout_bps=%lld turnover_bps=%lld median_cost=%lld score=%lld",
             state->sku_count, onhand, state->cash, revenue, state->cogs, state->holding,
             sold, stock_bps, turn_bps, median_cost(state), score);
}
