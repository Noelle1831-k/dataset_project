#include "app.h"

long long median_value(const long long *values, int count) {
    if (count == 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

long long mean_value(const long long *values, int count) {
    if (count == 0) {
        return 0;
    }
    long long total = 0;
    for (int i = 0; i < count; i += 1) {
        total += values[i];
    }
    return total / count;
}

int busiest_sector(Armada *state) {
    long long counts[SECTOR_MAX + 1];
    for (int i = 0; i <= SECTOR_MAX; i += 1) {
        counts[i] = 0;
    }
    for (int i = 0; i < state->count; i += 1) {
        counts[state->ships[i].sector] += 1;
    }
    int best = -1;
    long long best_count = 0;
    for (int sector = SECTOR_MIN; sector <= SECTOR_MAX; sector += 1) {
        if (counts[sector] > best_count) {
            best_count = counts[sector];
            best = sector;
        }
    }
    return best;
}

static int compare_power(const void *left, const void *right) {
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

int collect_powers(Armada *state, long long *out) {
    for (int i = 0; i < state->count; i += 1) {
        out[i] = state->ships[i].power;
    }
    qsort(out, (size_t)state->count, sizeof(long long), compare_power);
    return state->count;
}

void cmd_stats(Armada *state, Args *args) {
    if (args->argc != 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long powers[MAX_SHIPS];
    int count = collect_powers(state, powers);
    long long hull_total = 0;
    for (int i = 0; i < state->count; i += 1) {
        hull_total += state->ships[i].hull;
    }
    long long power_total = 0;
    for (int i = 0; i < count; i += 1) {
        power_total += powers[i];
    }
    printf("OK STATS ships=%d credits=%lld fuel=%lld power_total=%lld hull_total=%lld "
           "mean_power=%lld median_power=%lld top_sector=%d destroyed=%lld\n",
           count, state->credits, state->fuel, power_total, hull_total,
           mean_value(powers, count), median_value(powers, count),
           busiest_sector(state), state->destroyed);
}
