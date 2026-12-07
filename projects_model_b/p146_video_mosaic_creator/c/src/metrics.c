#include "common.h"

static int cmp_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int64_t met_median(const int64_t *values, int n) {
    int64_t sorted[MAX_CELLS];
    if (n <= 0) {
        return 0;
    }
    if (n > MAX_CELLS) {
        n = MAX_CELLS;
    }
    memcpy(sorted, values, (size_t)n * sizeof(int64_t));
    qsort(sorted, (size_t)n, sizeof(int64_t), cmp_i64);
    return sorted[(n - 1) / 2];
}

int64_t met_percentile(const int64_t *values, int n, int percent) {
    int64_t sorted[MAX_CELLS];
    int index;
    if (n <= 0) {
        return 0;
    }
    if (n > MAX_CELLS) {
        n = MAX_CELLS;
    }
    memcpy(sorted, values, (size_t)n * sizeof(int64_t));
    qsort(sorted, (size_t)n, sizeof(int64_t), cmp_i64);
    index = (n * percent) / 100;
    if (index >= n) {
        index = n - 1;
    }
    return sorted[index];
}

int64_t met_outliers(const int64_t *values, int n, int64_t median_value) {
    int64_t limit = median_value * 2;
    int64_t total = 0;
    int i;
    for (i = 0; i < n; i += 1) {
        if (values[i] > limit) {
            total += 1;
        }
    }
    return total;
}

void met_summarize(const Effect *rows, int n, int64_t capacity, RenderStats *stats) {
    int64_t values[MAX_CELLS];
    int64_t total = 0;
    int64_t loop = 0;
    int i;
    if (n > MAX_CELLS) {
        n = MAX_CELLS;
    }
    for (i = 0; i < n; i += 1) {
        values[i] = rows[i].eff;
        total += rows[i].eff;
        if (rows[i].eff > loop) {
            loop = rows[i].eff;
        }
    }
    stats->filled = n;
    stats->capacity = capacity;
    stats->loop_ms = loop;
    stats->total_ms = total;
    stats->mean_ms = dom_average(total, n);
    stats->median_ms = met_median(values, n);
    stats->p90_ms = met_percentile(values, n, 90);
    stats->outliers = met_outliers(values, n, stats->median_ms);
    stats->util_bp = capacity > 0 ? ((int64_t)n * SPEED_UNIT) / capacity : 0;
}

void met_emit(OutBuf *out, const char *fmt, ...) {
    va_list args;
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    va_start(args, fmt);
    vsnprintf(out->lines[out->count], MAX_LINE, fmt, args);
    va_end(args);
    out->count += 1;
}

void met_format_filter(OutBuf *out, int64_t min_motion, const char *tag, int matched) {
    met_emit(out, "FILTER min_motion=%" PRId64 " tag=%s matched=%d", min_motion, tag, matched);
}

void met_format_match(OutBuf *out, const Clip *clip, int cell) {
    char slot[16];
    if (cell < 0) {
        snprintf(slot, sizeof(slot), "-");
    } else {
        snprintf(slot, sizeof(slot), "%d", cell);
    }
    met_emit(out,
             "MATCH id=%s dur=%" PRId64 " motion=%" PRId64 " tag=%s cell=%s", clip->id,
             clip->duration_ms, clip->motion, clip->tag, slot);
}

void met_format_render(OutBuf *out, const RenderStats *stats, int64_t speed_bp) {
    met_emit(out,
             "RENDER speed_bp=%" PRId64 " cells=%" PRId64 "/%" PRId64
             " loop_ms=%" PRId64 " total_ms=%" PRId64 " mean_ms=%" PRId64
             " median_ms=%" PRId64 " p90_ms=%" PRId64 " outliers=%" PRId64
             " util_bp=%" PRId64,
             speed_bp, stats->filled, stats->capacity, stats->loop_ms, stats->total_ms,
             stats->mean_ms, stats->median_ms, stats->p90_ms, stats->outliers, stats->util_bp);
}

void met_format_top(OutBuf *out, int rank, const Effect *row) {
    met_emit(out, "TOP rank=%d id=%s motion=%" PRId64 " eff_ms=%" PRId64, rank, row->clip.id,
             row->clip.motion, row->eff);
}
