#include "app.h"

int median_of(const int *values, int n) {
    if (n <= 0) {
        return 0;
    }
    int arr[MAX_HEROES];
    for (int i = 0; i < n; i += 1) {
        arr[i] = values[i];
    }
    for (int i = 1; i < n; i += 1) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j -= 1;
        }
        arr[j + 1] = key;
    }
    if (n % 2 == 1) {
        return arr[n / 2];
    }
    return (arr[n / 2 - 1] + arr[n / 2]) / 2;
}

void stats_lines(const Store *store, Lines *out) {
    char buf[128];
    Hero arr[MAX_HEROES];
    int n = store_sorted(store, arr);
    lines_clear(out);
    snprintf(buf, sizeof(buf), "STATS %d", n);
    lines_push(out, buf);
    int counts[ROLE_COUNT];
    role_counts(store, counts);
    for (int r = 0; r < ROLE_COUNT; r += 1) {
        snprintf(buf, sizeof(buf), "ROLE %s %d", ROLE_NAMES[r], counts[r]);
        lines_push(out, buf);
    }
    int sum_a = 0;
    int sum_d = 0;
    int sum_u = 0;
    int vals_a[MAX_HEROES];
    int vals_d[MAX_HEROES];
    int vals_u[MAX_HEROES];
    bool has_best = false;
    Hero best;
    for (int i = 0; i < n; i += 1) {
        sum_a += arr[i].atk;
        sum_d += arr[i].dfn;
        sum_u += arr[i].util;
        vals_a[i] = arr[i].atk;
        vals_d[i] = arr[i].dfn;
        vals_u[i] = arr[i].util;
        if (!has_best || hero_total(&arr[i]) > hero_total(&best)) {
            has_best = true;
            best = arr[i];
        }
    }
    int avg_a = 0;
    int avg_d = 0;
    int avg_u = 0;
    if (n > 0) {
        avg_a = sum_a / n;
        avg_d = sum_d / n;
        avg_u = sum_u / n;
    }
    snprintf(buf, sizeof(buf), "TOTAL %d %d %d", sum_a, sum_d, sum_u);
    lines_push(out, buf);
    snprintf(buf, sizeof(buf), "AVG %d %d %d", avg_a, avg_d, avg_u);
    lines_push(out, buf);
    snprintf(buf, sizeof(buf), "MEDIAN %d %d %d",
             median_of(vals_a, n), median_of(vals_d, n), median_of(vals_u, n));
    lines_push(out, buf);
    if (!has_best) {
        lines_push(out, "BEST - 0");
    } else {
        snprintf(buf, sizeof(buf), "BEST %s %d", best.hid, hero_total(&best));
        lines_push(out, buf);
    }
}

void eval_lines(const Breakdown *info, Lines *out) {
    char buf[128];
    lines_clear(out);
    snprintf(buf, sizeof(buf), "EVAL %d", info->score);
    lines_push(out, buf);
    snprintf(buf, sizeof(buf), "STAT %d", info->stats);
    lines_push(out, buf);
    snprintf(buf, sizeof(buf), "COVER %d %d", info->cover, info->distinct);
    lines_push(out, buf);
    snprintf(buf, sizeof(buf), "SYN %d", info->synergy);
    lines_push(out, buf);
    snprintf(buf, sizeof(buf), "PENALTY %d", info->penalty);
    lines_push(out, buf);
}
