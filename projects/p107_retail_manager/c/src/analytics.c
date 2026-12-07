#include "app.h"

static long long floor_div(long long value, long long divisor) {
    long long quotient = value / divisor;
    long long remainder = value % divisor;
    if (remainder != 0 && value < 0) {
        quotient -= 1;
    }
    return quotient;
}

static int compare_profit(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

long long demand_for(const GameState *state, const Sku *sku, long long reputation) {
    long long base = 12 + reputation / 4;
    long long demand = 0;
    if (sku->price <= sku->cost) {
        demand = base * 3 / 2;
    } else {
        long long markup = (sku->price - sku->cost) * 10000 / sku->cost;
        if (markup <= 5000) {
            demand = base * 3 / 2;
        } else if (markup <= 10000) {
            demand = base;
        } else if (markup <= 20000) {
            demand = base * 3 / 4;
        } else {
            demand = base / 2;
        }
    }
    int count = staff_count(state);
    if (count == 0) {
        demand = demand / 2;
    } else {
        long long bonus = (long long)count * 3;
        if (bonus > 15) {
            bonus = 15;
        }
        demand += bonus;
    }
    if (demand < 1) {
        demand = 1;
    }
    return demand;
}

const char *advance_game(GameState *state, long long days) {
    if (!state->ready) {
        return "STATE";
    }
    if (state->cash < 0) {
        return "BANKRUPT";
    }
    if (!in_range(days, 1, MAX_DAYS)) {
        return "ARG";
    }
    for (long long d = 0; d < days; ++d) {
        long long bill = total_wages(state);
        state->wages += bill;
        state->cash -= bill;
        long long start_rep = state->reputation;
        long long fills = 0;
        long long shorts = 0;
        for (int i = 0; i < state->sku_count; ++i) {
            Sku *sku = &state->skus[i];
            if (sku->price <= 0 || sku->qty <= 0) {
                continue;
            }
            long long want = demand_for(state, sku, start_rep);
            long long sold = want;
            if (sold > sku->qty) {
                sold = sku->qty;
            }
            if (sold < want) {
                state->lost += want - sold;
                state->stockouts += 1;
                sku->stockouts += 1;
                shorts += 1;
            } else {
                fills += 1;
            }
            if (sold > 0) {
                long long revenue = sold * sku->price;
                sku->revenue += revenue;
                state->revenue += revenue;
                sku->cogs += sold * sku->cost;
                state->cogs += sold * sku->cost;
                sku->sold += sold;
                sku->qty -= sold;
                state->units_sold += sold;
                state->cash += revenue;
            }
        }
        state->reputation = start_rep + fills - 2 * shorts;
        if (state->reputation > 100) {
            state->reputation = 100;
        }
        if (state->reputation < 0) {
            state->reputation = 0;
        }
        state->day += 1;
        if (state->cash < 0) {
            break;
        }
    }
    return NULL;
}

void print_stats(const GameState *state) {
    long long active = 0;
    long long profits[MAX_SKUS];
    int profit_count = 0;
    for (int i = 0; i < state->sku_count; ++i) {
        const Sku *sku = &state->skus[i];
        if (sku->price > 0) {
            active += 1;
        }
        if (sku->sold > 0) {
            profits[profit_count] = sku->revenue - sku->cogs;
            profit_count += 1;
        }
    }
    long long gross = state->revenue - state->cogs;
    long long net = gross - state->wages;
    long long avg = 0;
    long long median = 0;
    if (profit_count > 0) {
        long long total = 0;
        for (int i = 0; i < profit_count; ++i) {
            total += profits[i];
        }
        avg = floor_div(total, profit_count);
        qsort(profits, (size_t)profit_count, sizeof(long long), compare_profit);
        median = profits[(profit_count - 1) / 2];
    }
    printf("STATS skus=%d active=%lld sold=%lld revenue=%lld cogs=%lld wages=%lld gross=%lld net=%lld lost=%lld avg=%lld median=%lld\n",
           state->sku_count, active, state->units_sold, state->revenue, state->cogs,
           state->wages, gross, net, state->lost, avg, median);
}
