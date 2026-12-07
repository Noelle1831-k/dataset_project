#include "app.h"

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int median_prices(const int *prices, int count) {
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return prices[count / 2];
    }
    int lo = prices[count / 2 - 1];
    int hi = prices[count / 2];
    return (lo + hi) / 2;
}

static int mean_prices(const int *prices, int count) {
    if (count == 0) {
        return 0;
    }
    int total = 0;
    int i;
    for (i = 0; i < count; i += 1) {
        total += prices[i];
    }
    return total / count;
}

void cmd_stats(const State *state, int undo_depth, char *out) {
    int prices[MAX_DISHES];
    int price_count = collect_prices(state, prices, MAX_DISHES);
    qsort(prices, (size_t)price_count, sizeof(int), compare_ints);
    int net = state->revenue - state->cost;
    BestDish best = best_by_net(state);
    buf_printf(out, OUT_CAP, "CASH %d\n", state->cash);
    buf_printf(out, OUT_CAP, "TICK %d\n", state->tick);
    buf_printf(out, OUT_CAP, "STOCK %d\n", state->stock);
    buf_printf(out, OUT_CAP, "DISHES %d\n", state->dish_count);
    buf_printf(out, OUT_CAP, "STAFF %d\n", state->staff_count);
    buf_printf(out, OUT_CAP, "ACTIVE %d\n", count_active_staff(state));
    buf_printf(out, OUT_CAP, "REVENUE %d\n", state->revenue);
    buf_printf(out, OUT_CAP, "PROFIT %d\n", net);
    buf_printf(out, OUT_CAP, "PLATES %d\n", state->plates);
    buf_printf(out, OUT_CAP, "UNITCOST %d\n", UNIT_COST);
    buf_printf(out, OUT_CAP, "UNDO %d\n", undo_depth);
    buf_printf(out, OUT_CAP, "AVGPRICE %d\n", mean_prices(prices, price_count));
    buf_printf(out, OUT_CAP, "MEDIAN %d\n", median_prices(prices, price_count));
    if (best.found) {
        buf_printf(out, OUT_CAP, "TOP %s %d", best.name, best.net);
    } else {
        buf_printf(out, OUT_CAP, "TOP - 0");
    }
}
