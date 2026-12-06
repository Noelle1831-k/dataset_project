#include "app.h"

static int cmp_ll(const void *a, const void *b) {
    ll left = *(const ll *)a;
    ll right = *(const ll *)b;
    if (left < right) {
        return -1;
    }
    return left > right ? 1 : 0;
}

static void count_values(const Race *race, ll *vals, int *n) {
    int i = 0;
    *n = race->n;
    while (i < race->n) {
        vals[i] = race->cars[i].progress;
        i += 1;
    }
}

void stats_line(const Race *race, char *out, int cap) {
    ll vals[MAX_FIELD];
    int n = 0;
    count_values(race, vals, &n);
    ll total = 0;
    int i = 0;
    while (i < n) {
        total += vals[i];
        i += 1;
    }
    ll mean = n > 0 ? total / n : 0;
    ll median = 0;
    if (n > 0) {
        ll ordered[MAX_FIELD];
        int j = 0;
        while (j < n) {
            ordered[j] = vals[j];
            j += 1;
        }
        qsort(ordered, (size_t)n, sizeof(ll), cmp_ll);
        if (n % 2 == 1) {
            median = ordered[n / 2];
        } else {
            median = (ordered[n / 2 - 1] + ordered[n / 2]) / 2;
        }
    }
    ll top = 0;
    ll low = 0;
    if (n > 0) {
        top = vals[0];
        low = vals[0];
        i = 0;
        while (i < n) {
            if (vals[i] > top) {
                top = vals[i];
            }
            if (vals[i] < low) {
                low = vals[i];
            }
            i += 1;
        }
    }
    int damaged = 0;
    int finished = 0;
    i = 0;
    while (i < race->n) {
        if (race->cars[i].damage > 0) {
            damaged += 1;
        }
        if (race->cars[i].finished) {
            finished += 1;
        }
        i += 1;
    }
    snprintf(out, (size_t)cap, "STATS %s %lld %lld %lld %lld %lld %d %d",
             race->rid, total, mean, median, top, low, damaged, finished);
}
