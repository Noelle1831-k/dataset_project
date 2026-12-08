#include "common.h"

static int cmp_i64(const void *pa, const void *pb) {
    int64_t left = *(const int64_t *)pa;
    int64_t right = *(const int64_t *)pb;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int64_t pick_percentile(const int64_t *values, size_t n, int pct) {
    if (n == 0) {
        return 0;
    }
    return values[(size_t)(((int64_t)(n - 1) * pct) / 100)];
}

static int64_t pick_median(const int64_t *values, size_t n) {
    if (n == 0) {
        return 0;
    }
    if (n % 2 == 1) {
        return values[n / 2];
    }
    return (values[n / 2 - 1] + values[n / 2]) / 2;
}

void met_report(const Registry *reg, const Mosaic *mosaic, Report *out) {
    int64_t deltas[MAX_CELLS];
    size_t filled = 0;
    int64_t fit_total = 0;
    const int total = mosaic->cols * mosaic->rows;
    for (int i = 0; i < total; i += 1) {
        const char *tid = reg_slot(mosaic, i);
        if (tid[0] == '\0') {
            continue;
        }
        const Tile *tile = reg_tile_const(reg, tid);
        if (tile == NULL) {
            continue;
        }
        RGB target = dom_target(mosaic->cols, mosaic->rows, i);
        RGB colour;
        colour.r = tile->r;
        colour.g = tile->g;
        colour.b = tile->b;
        deltas[filled] = (int64_t)dom_delta(target, colour);
        filled += 1;
        fit_total += (int64_t)dom_fit(mosaic->mode, target, colour);
    }
    qsort(deltas, filled, sizeof(int64_t), cmp_i64);
    memset(out, 0, sizeof(Report));
    snprintf(out->mid, sizeof(out->mid), "%s", mosaic->mid);
    out->cells = (int64_t)total;
    out->filled = (int64_t)filled;
    out->coverage = out->filled * 10000 / out->cells;
    out->mode = mosaic->mode;
    if (filled > 0) {
        int64_t sum = 0;
        for (size_t i = 0; i < filled; i += 1) {
            sum += deltas[i];
        }
        out->mean = sum / (int64_t)filled;
        int64_t avg_fit = fit_total / (int64_t)filled;
        out->score = avg_fit * out->coverage / 10000;
    }
    out->p50 = pick_median(deltas, filled);
    out->p90 = pick_percentile(deltas, filled, 90);
}

void met_format_report(const Report *report, char *out, size_t cap) {
    snprintf(out, cap,
             "REPORT mid=%s cells=%" PRId64 " filled=%" PRId64
             " coverage_bp=%" PRId64 " mode=%s mean_delta=%" PRId64
             " p50_delta=%" PRId64 " p90_delta=%" PRId64 " score=%" PRId64,
             report->mid, report->cells, report->filled, report->coverage,
             dom_mode_name(report->mode), report->mean, report->p50,
             report->p90, report->score);
}

void met_format_filter_head(int count, int64_t total_tiles, char *out,
                            size_t cap) {
    snprintf(out, cap, "OK FILTER count=%d tiles=%" PRId64, count,
             total_tiles);
}

void met_format_hit(const Hit *hit, char *out, size_t cap) {
    snprintf(out, cap, "TILE tid=%s dist=%d stock=%" PRId64, hit->tid,
             hit->dist, hit->stock);
}
