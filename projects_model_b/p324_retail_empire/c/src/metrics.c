#include "common.h"

void lines_add(Lines *lines, const char *text) {
    if (lines->count >= MAX_LINES) return;
    snprintf(lines->items[lines->count].text, LINE_CAP, "%s", text);
    lines->count += 1;
}

void met_store_line(const Store *store, char *out, size_t cap) {
    snprintf(out, cap,
             "STORE %s REGION=%s NET=%" PRId64 " CASH=%" PRId64
             " REVENUE=%" PRId64 " UNITS=%" PRId64 " DAYS=%" PRId64
             " STOCK=%" PRId64,
             store->sid, store->region, dom_net_profit(store), store->cash,
             store->revenue, store->units, store->days, dom_stock_units(store));
}

void met_total_line(const Registry *reg, char *out, size_t cap) {
    Totals totals = reg_totals(reg);
    snprintf(out, cap,
             "TOTAL COUNT=%" PRId64 " NET=%" PRId64 " REVENUE=%" PRId64
             " UNITS=%" PRId64 " STOCK=%" PRId64,
             totals.count, totals.net, totals.revenue, totals.units, totals.stock);
}

static int64_t floor_div(int64_t value, int64_t divisor) {
    if (value >= 0) return value / divisor;
    return -((-value + divisor - 1) / divisor);
}

static int compare_values(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) return -1;
    if (left > right) return 1;
    return 0;
}

Stats met_calculate_stats(Registry *reg) {
    int64_t values[MAX_STORES];
    Store *ordered[MAX_STORES];
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    int count = reg_ordered(reg, ordered, MAX_STORES);
    for (int i = 0; i < count; ++i) values[i] = dom_net_profit(ordered[i]);
    qsort(values, (size_t)count, sizeof(int64_t), compare_values);
    stats.count = count;
    if (count == 0) return stats;
    int64_t total = 0;
    for (int i = 0; i < count; ++i) total += values[i];
    stats.mean = floor_div(total, stats.count);
    stats.median = values[count / 2];
    if (count % 2 == 0) {
        stats.median = floor_div(values[count / 2 - 1] + values[count / 2], 2);
    }
    stats.p90 = values[(count - 1) * 9 / 10];
    stats.top = values[count - 1];
    for (int i = 0; i < count; ++i) {
        if (stats.median > 0 && values[i] > stats.median * 2) stats.outliers += 1;
    }
    return stats;
}

void met_stats_line(Registry *reg, char *out, size_t cap) {
    Stats stats = met_calculate_stats(reg);
    if (stats.count == 0) {
        snprintf(out, cap, "STATS COUNT=0");
        return;
    }
    snprintf(out, cap,
             "STATS COUNT=%" PRId64 " MEAN_NET=%" PRId64 " MEDIAN_NET=%" PRId64
             " P90_NET=%" PRId64 " TOP_NET=%" PRId64 " OUTLIERS=%" PRId64,
             stats.count, stats.mean, stats.median, stats.p90,
             stats.top, stats.outliers);
}
