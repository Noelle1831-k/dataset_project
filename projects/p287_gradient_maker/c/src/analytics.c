#include "app.h"

void hex_of(int r, int g, int b, char *out) {
    const char *digits = "0123456789ABCDEF";
    out[0] = digits[r / 16];
    out[1] = digits[r % 16];
    out[2] = digits[g / 16];
    out[3] = digits[g % 16];
    out[4] = digits[b / 16];
    out[5] = digits[b % 16];
    out[6] = '\0';
}

int lerp_channel(int a, int b, int num, int den) {
    int delta = (b - a) * num;
    if (delta >= 0) {
        return a + delta / den;
    }
    return a - (-delta) / den;
}

void sample_lines(const Gradient *g, int n, Out *out) {
    Stop stops[MAX_STOPS];
    int count = g->stop_count;
    int i;
    sorted_stops(g, stops);
    out_pushf(out, "SAMPLES %d", n);
    for (i = 0; i < n; i += 1) {
        int pos = (i * 100) / (n - 1);
        int r = 0;
        int gv = 0;
        int b = 0;
        char hx[7];
        if (pos <= stops[0].pos) {
            r = stops[0].r;
            gv = stops[0].g;
            b = stops[0].b;
        } else if (pos >= stops[count - 1].pos) {
            r = stops[count - 1].r;
            gv = stops[count - 1].g;
            b = stops[count - 1].b;
        } else {
            int idx = coverage_index(stops, count, pos);
            const Stop *left = &stops[idx];
            const Stop *right = &stops[idx + 1];
            int den = right->pos - left->pos;
            int num = pos - left->pos;
            r = lerp_channel(left->r, right->r, num, den);
            gv = lerp_channel(left->g, right->g, num, den);
            b = lerp_channel(left->b, right->b, num, den);
        }
        hex_of(r, gv, b, hx);
        out_pushf(out, "%d %s", pos, hx);
    }
}

void handle_sample(const Store *store, char **args, int argc, Out *out) {
    int idx;
    int n = 0;
    if (argc != 2) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!valid_id(args[0])) {
        out_push(out, "ERR ID");
        return;
    }
    idx = gradient_find(store, args[0]);
    if (idx < 0) {
        out_push(out, "ERR NOID");
        return;
    }
    if (!parse_int(args[1], &n) || !in_range(n, 2, 64)) {
        out_push(out, "ERR RANGE");
        return;
    }
    if (store->items[idx].stop_count == 0) {
        out_push(out, "ERR EMPTY");
        return;
    }
    sample_lines(&store->items[idx], n, out);
}

static int span_cmp(const void *pa, const void *pb) {
    const int *a = (const int *)pa;
    const int *b = (const int *)pb;
    if (*a != *b) {
        return *a < *b ? -1 : 1;
    }
    return 0;
}

void stats_lines(const Store *store, Out *out) {
    int count = 0;
    int linear = 0;
    int radial = 0;
    int maxstops = 0;
    int op_total = 0;
    int lum_total = 0;
    int dark = 0;
    int spans[MAX_GRADIENTS];
    int i;
    int bright;
    int meanop;
    int meanlum;
    int median = 0;
    int stops_total;
    for (i = 0; i < store->count; i += 1) {
        const Gradient *g = &store->items[i];
        int sc = stop_count(g);
        count += 1;
        if (g->type == 0) {
            linear += 1;
        } else {
            radial += 1;
        }
        if (sc > maxstops) {
            maxstops = sc;
        }
        op_total += g->opacity;
        lum_total += mean_lum(g);
        if (mean_lum(g) < DARK_LIMIT) {
            dark += 1;
        }
        spans[i] = span_width(g);
    }
    bright = count - dark;
    meanop = count > 0 ? op_total / count : 0;
    meanlum = count > 0 ? lum_total / count : 0;
    qsort(spans, (size_t)count, sizeof(int), span_cmp);
    if (count > 0) {
        median = spans[(count - 1) / 2];
    }
    stops_total = filtered_stop_total(store, "all");
    out_pushf(out, "STATS count=%d linear=%d radial=%d stops=%d meanop=%d medianspan=%d maxstops=%d meanlum=%d dark=%d bright=%d",
              count, linear, radial, stops_total, meanop, median, maxstops, meanlum, dark, bright);
}
