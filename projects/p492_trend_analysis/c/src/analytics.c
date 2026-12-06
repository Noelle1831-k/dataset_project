#include "app.h"

char *category_report(Store *store, const char *cat) {
    Item **rows = NULL;
    size_t count = by_category(store, cat, &rows);
    if (count == 0) {
        free(rows);
        return fmt_alloc("CAT %s 0 0 0 0 0 0", cat);
    }
    long long total = 0;
    long long mood = 0;
    long long best = -1;
    size_t idx = 0;
    while (idx < count) {
        Item *item = rows[idx];
        total = total + item->score;
        mood = mood + item->sent;
        if (item->score > best) {
            best = item->score;
        }
        idx += 1;
    }
    long long avg = trunc_div(total, (long long)count);
    long long avg_mood = trunc_div(mood, (long long)count);
    free(rows);
    return fmt_alloc("CAT %s %zu %lld %lld %lld %lld %lld",
                     cat, count, total, avg, best, mood, avg_mood);
}

long long median_score(Store *store) {
    Item **rows = NULL;
    size_t n = score_order(store, &rows);
    if (n == 0) {
        free(rows);
        return 0;
    }
    long long value = 0;
    if (n % 2 == 1) {
        value = rows[n / 2]->score;
    } else {
        long long left = rows[n / 2 - 1]->score;
        long long right = rows[n / 2]->score;
        value = trunc_div(left + right, 2);
    }
    free(rows);
    return value;
}

long long distinct_categories(Store *store) {
    long long seen = 0;
    int idx = 0;
    while (idx < 8) {
        Item **rows = NULL;
        size_t count = by_category(store, CATEGORIES[idx], &rows);
        if (count > 0) {
            seen = seen + 1;
        }
        free(rows);
        idx += 1;
    }
    return seen;
}

char *global_report(Store *store) {
    Item **rows = NULL;
    size_t n = all_items(store, &rows);
    long long total = 0;
    size_t idx = 0;
    while (idx < n) {
        total = total + rows[idx]->score;
        idx += 1;
    }
    free(rows);
    n = store_size(store);
    long long avg = trunc_div(total, (long long)n);
    long long med = median_score(store);
    long long views = total_views(store);
    long long cats = distinct_categories(store);
    return fmt_alloc("STATS %zu %lld %lld %lld %lld %lld",
                     n, total, avg, med, views, cats);
}
