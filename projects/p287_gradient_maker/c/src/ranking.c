#include "app.h"

static const char *const METRICS[] = {"stops", "span", "alpha", "lum"};
static const char *const FILTERS[] = {"all", "linear", "radial", "dark", "bright"};

int metric_value(const Gradient *g, const char *metric) {
    if (strcmp(metric, "stops") == 0) {
        return stop_count(g);
    }
    if (strcmp(metric, "span") == 0) {
        return span_width(g);
    }
    if (strcmp(metric, "alpha") == 0) {
        return g->opacity;
    }
    return mean_lum(g);
}

static int row_cmp(const void *pa, const void *pb) {
    const RankRow *a = (const RankRow *)pa;
    const RankRow *b = (const RankRow *)pb;
    if (a->value != b->value) {
        return a->value > b->value ? -1 : 1;
    }
    return strcmp(a->gid, b->gid);
}

int rank_rows(const Store *store, const char *flt, const char *metric, RankRow *rows) {
    int idxs[MAX_GRADIENTS];
    int n = candidate_indices(store, flt, idxs);
    int i;
    for (i = 0; i < n; i += 1) {
        const Gradient *g = &store->items[idxs[i]];
        rows[i].value = metric_value(g, metric);
        strncpy(rows[i].gid, g->gid, ID_MAX);
        rows[i].gid[ID_MAX] = '\0';
    }
    qsort(rows, (size_t)n, sizeof(RankRow), row_cmp);
    return n;
}

void handle_top(const Store *store, char **args, int argc, Out *out) {
    int k = 0;
    int metric;
    int flt = 0;
    int total;
    int i;
    RankRow rows[MAX_GRADIENTS];
    if (argc < 2 || argc > 3) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!parse_int(args[0], &k) || !in_range(k, 1, TOP_LIMIT)) {
        out_push(out, "ERR RANGE");
        return;
    }
    metric = pick_option(args[1], METRICS, 4);
    if (metric < 0) {
        out_push(out, "ERR METRIC");
        return;
    }
    if (argc == 3) {
        flt = pick_option(args[2], FILTERS, 5);
        if (flt < 0) {
            out_push(out, "ERR FILTER");
            return;
        }
    }
    total = rank_rows(store, FILTERS[flt], METRICS[metric], rows);
    if (total > k) {
        total = k;
    }
    out_pushf(out, "TOP %d", total);
    for (i = 0; i < total; i += 1) {
        out_pushf(out, "%d %s %d", i + 1, rows[i].gid, rows[i].value);
    }
}
