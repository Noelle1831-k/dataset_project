#include "app.h"

const char *format_stats(const Store *store, char *output, size_t capacity) {
    int count = store->count;
    if (count == 0) {
        snprintf(output, capacity, "STATS 0 0 0 0 0 0 0 -");
        return NULL;
    }
    long long total_pos = 0;
    long long total_r = 0;
    long long total_g = 0;
    long long total_b = 0;
    long long total_a = 0;
    int low = store->items[0].pos;
    int high = low;
    for (int index = 0; index < count; index++) {
        const Stop *item = &store->items[index];
        total_pos += item->pos;
        total_r += item->r;
        total_g += item->g;
        total_b += item->b;
        total_a += item->a;
        if (item->pos < low) {
            low = item->pos;
        }
        if (item->pos > high) {
            high = item->pos;
        }
    }
    RankRow rows[MAX_STOPS];
    int ranked_count;
    ranked_stops(store, rows, &ranked_count);
    const char *brightest = ranked_count > 0 ? rows[0].sid : "-";
    snprintf(output, capacity, "STATS %d %lld %lld %lld %lld %lld %d %s",
             count, total_pos / count, total_r / count, total_g / count,
             total_b / count, total_a / count, high - low, brightest);
    return NULL;
}
