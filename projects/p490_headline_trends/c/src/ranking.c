#include "app.h"

static long long rank_clock;

long long score_of(const Item *item, long long clock) {
    long long age = clock - item->created_at;
    if (age < 0) {
        age = 0;
    }
    long long fresh = 5000 - age * 7;
    if (fresh < 0) {
        fresh = 0;
    }
    long long engage = item->views * 100 + item->reactions * 50;
    long long quality = 1000 + div_trunc(item->sentiment, 10);
    if (quality < 0) {
        quality = 0;
    }
    return (engage * quality) / 1000 + fresh;
}

static int compare_rank(const void *left, const void *right) {
    const Item *a = (const Item *) left;
    const Item *b = (const Item *) right;
    long long sa = score_of(a, rank_clock);
    long long sb = score_of(b, rank_clock);
    if (sa != sb) {
        return sa > sb ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

int top_k(Globals *g, long long limit, Item *out, int max_out) {
    int count = g->count;
    if (count <= 0) {
        return 0;
    }
    Item *copy = (Item *) malloc((size_t) count * sizeof(Item));
    if (copy == NULL) {
        return 0;
    }
    for (int i = 0; i < count; i += 1) {
        copy[i] = g->items[i];
    }
    rank_clock = g->clock;
    qsort(copy, (size_t) count, sizeof(Item), compare_rank);
    int total = count;
    if (limit < (long long) total) {
        total = (int) limit;
    }
    if (total > max_out) {
        total = max_out;
    }
    for (int i = 0; i < total; i += 1) {
        out[i] = copy[i];
    }
    free(copy);
    return total;
}
