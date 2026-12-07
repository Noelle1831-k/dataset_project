#include "app.h"

static char g_cats[MAX_ITEMS][25];
static int g_cat_count[MAX_ITEMS];
static long long g_cat_total[MAX_ITEMS];

long long ana_mean(long long value_sum, int count) {
    if (count <= 0) {
        return 0;
    }
    return value_sum / (long long)count;
}

long long ana_median(const long long *values, int count) {
    static long long sorted[MAX_ITEMS];
    int i = 0;
    int j = 0;
    int mid = 0;
    if (count <= 0) {
        return 0;
    }
    for (i = 0; i < count; i += 1) {
        sorted[i] = values[i];
    }
    for (i = 0; i < count; i += 1) {
        long long best = sorted[i];
        int best_pos = i;
        for (j = i + 1; j < count; j += 1) {
            if (sorted[j] < best) {
                best = sorted[j];
                best_pos = j;
            }
        }
        if (best_pos != i) {
            sorted[best_pos] = sorted[i];
            sorted[i] = best;
        }
    }
    mid = count / 2;
    if (count % 2 == 1) {
        return sorted[mid];
    }
    return (sorted[mid - 1] + sorted[mid]) / 2;
}

void ana_stats(Store *store, OutBuf *out) {
    long long qty_sum = store_total_qty(store);
    long long value_sum = store_total_value(store);
    int count = store->count;
    int expired = store_count_expired(store);
    int active = count - expired;
    int ncats = 0;
    int top = -1;
    int i = 0;
    int j = 0;
    char scratch[LINE_LEN];
    if (count > 0) {
        top = rank_best(store->items, count);
    }
    snprintf(scratch, sizeof(scratch), "STATS %d %lld %lld %d %d", count, qty_sum,
             value_sum, active, expired);
    out_add(out, scratch);
    out_add1(out, "MEAN %lld", ana_mean(value_sum, count));
    {
        static long long totals[MAX_ITEMS];
        for (i = 0; i < count; i += 1) {
            totals[i] = item_total(&store->items[i]);
        }
        out_add1(out, "MEDIAN %lld", ana_median(totals, count));
    }
    if (top < 0) {
        out_add(out, "TOP 0 0");
    } else {
        out_addf(out, "TOP %lld %lld", (long long)store->items[top].id,
                 item_total(&store->items[top]));
    }
    for (i = 0; i < count; i += 1) {
        Item *item = &store->items[i];
        int found = -1;
        for (j = 0; j < ncats; j += 1) {
            if (strcmp(g_cats[j], item->cat) == 0) {
                found = j;
                break;
            }
        }
        if (found < 0) {
            snprintf(g_cats[ncats], sizeof(g_cats[ncats]), "%s", item->cat);
            g_cat_count[ncats] = 1;
            g_cat_total[ncats] = item_total(item);
            ncats += 1;
        } else {
            g_cat_count[found] += 1;
            g_cat_total[found] += item_total(item);
        }
    }
    for (i = 0; i < ncats; i += 1) {
        int best = i;
        for (j = i + 1; j < ncats; j += 1) {
            if (g_cat_total[j] > g_cat_total[best]) {
                best = j;
                continue;
            }
            if (g_cat_total[j] == g_cat_total[best] && strcmp(g_cats[j], g_cats[best]) < 0) {
                best = j;
            }
        }
        if (best != i) {
            char tmp_cat[25];
            int tmp_count = g_cat_count[i];
            long long tmp_total = g_cat_total[i];
            snprintf(tmp_cat, sizeof(tmp_cat), "%s", g_cats[i]);
            snprintf(g_cats[i], sizeof(g_cats[i]), "%s", g_cats[best]);
            g_cat_count[i] = g_cat_count[best];
            g_cat_total[i] = g_cat_total[best];
            snprintf(g_cats[best], sizeof(g_cats[best]), "%s", tmp_cat);
            g_cat_count[best] = tmp_count;
            g_cat_total[best] = tmp_total;
        }
    }
    out_add1(out, "CATS %lld", (long long)ncats);
    for (i = 0; i < ncats; i += 1) {
        snprintf(scratch, sizeof(scratch), "CAT %s %d %lld", g_cats[i], g_cat_count[i],
                 g_cat_total[i]);
        out_add(out, scratch);
    }
}
