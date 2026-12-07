#include "common.h"

static int compare_i64(const void *left, const void *right) {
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

int64_t met_percentile(const int64_t *values, int count, int num) {
    if (count <= 0) {
        return 0;
    }
    int64_t index = ((int64_t)num * count + 9) / 10 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= count) {
        index = count - 1;
    }
    return values[index];
}

int64_t met_median(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

int64_t met_mean_bps(int64_t total, int64_t count) {
    if (count <= 0) {
        return 0;
    }
    return total * 10000 / count;
}

Rollup met_rollup(const int64_t *values, int count) {
    Rollup summary;
    memset(&summary, 0, sizeof(summary));
    int64_t *ordered = (int64_t *)malloc(sizeof(int64_t) * (size_t)(count > 0 ? count : 1));
    if (ordered == NULL) {
        return summary;
    }
    for (int i = 0; i < count; i += 1) {
        ordered[i] = values[i];
    }
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_i64);
    int64_t total = 0;
    for (int i = 0; i < count; i += 1) {
        total += ordered[i];
    }
    int64_t mean_units = count > 0 ? total / count : 0;
    int64_t outliers = 0;
    for (int i = 0; i < count; i += 1) {
        int64_t distance = ordered[i] >= mean_units
            ? ordered[i] - mean_units : mean_units - ordered[i];
        if (distance > OUTLIER_BAND) {
            outliers += 1;
        }
    }
    summary.count = count;
    summary.sum = total;
    summary.mean_bps = met_mean_bps(total, count);
    summary.median = met_median(ordered, count);
    summary.p90 = met_percentile(ordered, count, 9);
    summary.spread = count > 0 ? ordered[count - 1] - ordered[0] : 0;
    summary.outliers = outliers;
    free(ordered);
    return summary;
}

void met_format_find(Output *out, const char *nb, int64_t total, int64_t matched,
                     const Idea *rows, int shown) {
    out_push(out, "FIND nb=%s total=%" PRId64 " matched=%" PRId64 " shown=%d",
             nb, total, matched, shown);
    for (int i = 0; i < shown; i += 1) {
        const Idea *idea = &rows[i];
        out_push(out, "IDX %d id=%s weight=%" PRId64 " label=%s color=%s tool=%s page=%s",
                 i + 1, idea->id, idea->weight, idea->label, idea->color,
                 idea->tool, idea->page);
    }
}

void met_format_board(Output *out, const char *nb, const PageScore *pages, int page_count,
                      const Rollup *summary, int64_t limit) {
    out_push(out, "BOARD nb=%s pages=%d ideas=%" PRId64 " sum=%" PRId64
             " mean_bps=%" PRId64 " median=%" PRId64 " p90=%" PRId64
             " spread=%" PRId64 " outliers=%" PRId64,
             nb, page_count, summary->count, summary->sum, summary->mean_bps,
             summary->median, summary->p90, summary->spread, summary->outliers);
    int shown = (int)(limit < page_count ? limit : page_count);
    for (int i = 0; i < shown; i += 1) {
        const PageScore *row = &pages[i];
        out_push(out, "PAGE %d id=%s score=%" PRId64 " ideas=%d mean_bps=%" PRId64
                 " order=%" PRId64,
                 i + 1, row->page_id, row->score, row->count,
                 met_mean_bps(row->score, row->count), row->order);
    }
}
