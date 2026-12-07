#include "app.h"

void collect_totals(const Store *store, long long *power, long long *cost, long long *synergy) {
    *power = 0;
    *cost = 0;
    *synergy = 0;
    for (int index = 0; index < store->count; index += 1) {
        *power += store->items[index].power;
        *cost += store->items[index].cost;
        *synergy += store->items[index].synergy;
    }
}

long long average_power(long long total, int count) {
    if (count == 0) { return 0; }
    return total / count;
}

int best_index(const Store *store) {
    if (store->count == 0) { return -1; }
    int best = 0;
    for (int index = 1; index < store->count; index += 1) {
        int left = rating(&store->items[index]);
        int right = rating(&store->items[best]);
        if (left > right || (left == right && strcmp(store->items[index].id, store->items[best].id) < 0)) {
            best = index;
        }
    }
    return best;
}

void stats_line(const Store *store, char *out, int cap) {
    long long power = 0;
    long long cost = 0;
    long long synergy = 0;
    collect_totals(store, &power, &cost, &synergy);
    int tanks = 0;
    int heals = 0;
    int dps = 0;
    int supports = 0;
    for (int index = 0; index < store->count; index += 1) {
        const char *role = store->items[index].role;
        if (strcmp(role, "TANK") == 0) { tanks += 1; }
        else if (strcmp(role, "HEAL") == 0) { heals += 1; }
        else if (strcmp(role, "DPS") == 0) { dps += 1; }
        else { supports += 1; }
    }
    int top = best_index(store);
    snprintf(out, (size_t)cap,
             "STATS classes=%d roles=TANK:%d HEAL:%d DPS:%d SUPPORT:%d power=%lld cost=%lld synergy=%lld avg_power=%lld top=%s",
             store->count, tanks, heals, dps, supports, power, cost, synergy,
             average_power(power, store->count), top < 0 ? "NONE" : store->items[top].id);
}
