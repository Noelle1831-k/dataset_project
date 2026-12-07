#include "app.h"

static int compare_power_desc(const void *left, const void *right) {
    const Strategy *a = (const Strategy *)left;
    const Strategy *b = (const Strategy *)right;
    if (a->power != b->power) {
        return a->power > b->power ? -1 : 1;
    }
    if (a->sid < b->sid) {
        return -1;
    }
    if (a->sid > b->sid) {
        return 1;
    }
    return 0;
}

static int compare_int_asc(const void *left, const void *right) {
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

int winrate_bp(const Strategy *strat) {
    if (strat->games <= 0) {
        return 0;
    }
    return (int)(((long long)strat->wins * 10000) / strat->games);
}

int score_of(const Strategy *strat) {
    int base = winrate_bp(strat);
    base += strat->power / 100;
    base += strat->turns / 50;
    return base;
}

void order_rows(Strategy *rows, int n) {
    qsort(rows, (size_t)n, sizeof(Strategy), compare_power_desc);
}

int median_power(int *values, int n) {
    if (n <= 0) {
        return 0;
    }
    qsort(values, (size_t)n, sizeof(int), compare_int_asc);
    int mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

void spread_values(const int *values, int n, int *high, int *low) {
    if (n <= 0) {
        *high = 0;
        *low = 0;
        return;
    }
    *high = values[0];
    *low = values[0];
    for (int i = 1; i < n; i += 1) {
        if (values[i] > *high) {
            *high = values[i];
        }
        if (values[i] < *low) {
            *low = values[i];
        }
    }
}
