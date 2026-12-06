#include "app.h"

Stats summarize(State *state, const char *category) {
    Stats stats;
    stats.count = 0;
    stats.min_price = 0;
    stats.max_price = 0;
    stats.avg_price = 0;
    stats.median_price = 0;
    stats.avg_rating = 0;
    stats.offers = 0;
    int capacity = state->count > 0 ? state->count : 1;
    long long *prices = (long long *)malloc(sizeof(long long) * (size_t)capacity);
    if (prices == NULL) {
        return stats;
    }
    int count = 0;
    long long rating_total = 0;
    int index = 0;
    while (index < state->count) {
        Product *product = state->items[index];
        if (in_category(product, category) && is_visible(product)) {
            prices[count] = best_price(product);
            rating_total += effective_rating(product);
            count += 1;
        }
        index += 1;
    }
    stats.count = (long long)count;
    if (count == 0) {
        free(prices);
        return stats;
    }
    int outer = 0;
    while (outer < count) {
        int inner = outer + 1;
        while (inner < count) {
            if (prices[inner] < prices[outer]) {
                long long swap = prices[outer];
                prices[outer] = prices[inner];
                prices[inner] = swap;
            }
            inner += 1;
        }
        outer += 1;
    }
    long long total = 0;
    int cursor = 0;
    while (cursor < count) {
        total += prices[cursor];
        cursor += 1;
    }
    stats.min_price = prices[0];
    stats.max_price = prices[count - 1];
    stats.avg_price = total / stats.count;
    stats.median_price = prices[(count - 1) / 2];
    stats.avg_rating = rating_total / stats.count;
    stats.offers = total_offers(state, category);
    free(prices);
    return stats;
}

void stats_line(State *state, const char *category, char *out, size_t cap) {
    Stats stats = summarize(state, category);
    snprintf(out, cap, "STATS %lld %lld %lld %lld %lld %lld %lld",
             stats.count, stats.min_price, stats.max_price, stats.avg_price,
             stats.median_price, stats.avg_rating, stats.offers);
}
