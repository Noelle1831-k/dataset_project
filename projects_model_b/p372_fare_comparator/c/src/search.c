#include "common.h"

const Quote *srch_rows[MAX_QUOTES];

static int srch_quote_cmp(const void *left, const void *right) {
    const Quote *a = *(const Quote *const *)left;
    const Quote *b = *(const Quote *const *)right;
    int order;
    if (a->fare != b->fare) {
        return a->fare < b->fare ? -1 : 1;
    }
    order = strcmp(a->provider, b->provider);
    if (order != 0) {
        return order;
    }
    return strcmp(a->route, b->route);
}

int srch_filter(Registry *reg, const char *mode, int64_t maximum) {
    int i;
    int count = 0;
    for (i = 0; i < reg->quote_count; ++i) {
        Quote *quote = &reg->quotes[i];
        if (strcmp(quote->mode, mode) == 0 && quote->fare <= maximum) {
            srch_rows[count++] = quote;
        }
    }
    qsort(srch_rows, (size_t)count, sizeof srch_rows[0], srch_quote_cmp);
    return count;
}

static int srch_row_cmp(const void *left, const void *right) {
    const Row *a = (const Row *)left;
    const Row *b = (const Row *)right;
    if (a->wins != b->wins) {
        return a->wins > b->wins ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

int srch_leaderboard(Registry *reg, int limit, Row *rows, int cap) {
    Row counts[MAX_PROVIDERS];
    int used = 0;
    int i;
    int j;
    int take;
    for (i = 0; i < reg->quote_count; ++i) {
        Quote *quote = &reg->quotes[i];
        if (!quote->best) {
            continue;
        }
        for (j = 0; j < used; ++j) {
            if (strcmp(counts[j].ident, quote->provider) == 0) {
                counts[j].wins += 1;
                break;
            }
        }
        if (j == used && used < MAX_PROVIDERS) {
            strcpy(counts[used].ident, quote->provider);
            counts[used].wins = 1;
            used += 1;
        }
    }
    qsort(counts, (size_t)used, sizeof counts[0], srch_row_cmp);
    take = used < limit ? used : limit;
    if (take > cap) {
        take = cap;
    }
    for (i = 0; i < take; ++i) {
        rows[i] = counts[i];
    }
    return take;
}

static int srch_value_cmp(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a != b) {
        return a < b ? -1 : 1;
    }
    return 0;
}

static int srch_route_cmp(const void *left, const void *right) {
    const char *a = *(const char *const *)left;
    const char *b = *(const char *const *)right;
    return strcmp(a, b);
}

void srch_stats(Registry *reg, Stats *stats) {
    static int64_t values[MAX_QUOTES];
    static const char *routes[MAX_QUOTES];
    int n = reg->quote_count;
    int i;
    int unique = 0;
    int64_t total = 0;
    memset(stats, 0, sizeof *stats);
    stats->count = n;
    if (n == 0) {
        return;
    }
    for (i = 0; i < n; ++i) {
        values[i] = reg->quotes[i].fare;
        routes[i] = reg->quotes[i].route;
    }
    qsort(values, (size_t)n, sizeof values[0], srch_value_cmp);
    qsort(routes, (size_t)n, sizeof routes[0], srch_route_cmp);
    for (i = 0; i < n; ++i) {
        total += values[i];
        if (i == 0 || strcmp(routes[i], routes[i - 1]) != 0) {
            unique += 1;
        }
    }
    stats->min_fare = values[0];
    stats->max_fare = values[n - 1];
    stats->mean = total / n;
    if (n % 2 == 1) {
        stats->median = values[n / 2];
    } else {
        stats->median = (values[n / 2 - 1] + values[n / 2]) / 2;
    }
    stats->p90 = values[((n - 1) * 90) / 100];
    stats->routes = unique;
}
