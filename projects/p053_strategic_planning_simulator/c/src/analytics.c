#include "app.h"

Agg collect(const Store *store) {
    Agg agg;
    agg.n_active = 0;
    agg.n_reserve = 0;
    agg.n_retired = 0;
    agg.sum_power = 0;
    agg.sum_cost = 0;
    agg.active_power = 0;
    int i = 0;
    while (i < store->count) {
        const Unit *unit = &store->units[i];
        if (strcmp(unit->status, "ACTIVE") == 0) {
            agg.n_active += 1;
            agg.active_power += unit->power;
            agg.sum_power += unit->power;
            agg.sum_cost += unit->cost;
        } else if (strcmp(unit->status, "RESERVE") == 0) {
            agg.n_reserve += 1;
            agg.sum_power += unit->power;
            agg.sum_cost += unit->cost;
        } else {
            agg.n_retired += 1;
        }
        i += 1;
    }
    return agg;
}

void op_eval(Store *store, char **args, int n) {
    (void)args;
    if (n != 0) {
        printf("ERR ARG\n");
        return;
    }
    Agg agg = collect(store);
    long long score = agg.active_power + 3 * agg.n_active - 2 * agg.n_retired;
    long long denom = agg.n_active;
    if (denom < 1) {
        denom = 1;
    }
    long long avg = agg.active_power / denom;
    long long best = best_power(store->units, store->count);
    printf("EVAL %lld %lld %lld\n", score, avg, best);
}

void op_stats(Store *store, char **args, int n) {
    (void)args;
    if (n != 0) {
        printf("ERR ARG\n");
        return;
    }
    Agg agg = collect(store);
    printf("STATS %lld %lld %lld %lld %lld %lld %lld\n",
           store->tick, store->budget, agg.n_active, agg.n_reserve,
           agg.n_retired, agg.sum_power, agg.sum_cost);
}
