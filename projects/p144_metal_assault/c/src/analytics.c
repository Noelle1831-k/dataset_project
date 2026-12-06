#include "app.h"

static int cmp_ints(const void *pa, const void *pb) {
    int a = *(const int *)pa;
    int b = *(const int *)pb;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int mean_of(const int *values, int n) {
    if (n <= 0) {
        return 0;
    }
    int total = 0;
    int i;
    for (i = 0; i < n; i += 1) {
        total += values[i];
    }
    return total / n;
}

int median_of(int *values, int n) {
    if (n <= 0) {
        return 0;
    }
    qsort(values, (size_t)n, sizeof(int), cmp_ints);
    return values[n / 2];
}

int max_of(const int *values, int n) {
    if (n <= 0) {
        return 0;
    }
    int best = values[0];
    int i;
    for (i = 1; i < n; i += 1) {
        if (values[i] > best) {
            best = values[i];
        }
    }
    return best;
}

char *stats_report(const World *w) {
    int values[MAX_SOLDIERS];
    int copy[MAX_SOLDIERS];
    int n = w->soldier_count;
    int ammo = 0;
    int i;
    for (i = 0; i < n; i += 1) {
        values[i] = w->soldiers[i].score;
        copy[i] = values[i];
        ammo += w->soldiers[i].ammo;
    }
    return make_msg("STATS soldiers=%d enemies_alive=%d enemies_total=%d kills=%d score_total=%d score_mean=%d score_median=%d score_max=%d funds=%d ammo_total=%d",
                    n, living_count(w), w->enemy_count, squad_kills(w), squad_score(w),
                    mean_of(values, n), median_of(copy, n), max_of(values, n),
                    w->funds, ammo);
}
