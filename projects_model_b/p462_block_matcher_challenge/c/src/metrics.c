#include "common.h"

StatusCode met_report(const Registry *reg, char *out, size_t capacity) {
    int64_t counts[6];
    int color_count = reg->board.colors;
    reg_color_counts(reg, counts);
    int64_t total = 0;
    for (int color = 0; color < color_count; color++) {
        total += counts[color];
    }
    int64_t mean = color_count == 0 ? 0 : total * 100 / color_count;
    int64_t minimum = counts[0];
    int64_t maximum = counts[0];
    for (int color = 1; color < color_count; color++) {
        if (counts[color] < minimum) {
            minimum = counts[color];
        }
        if (counts[color] > maximum) {
            maximum = counts[color];
        }
    }
    ColorRank ranking[6];
    char ranked[64];
    srch_rank_counts(counts, color_count, ranking);
    srch_format_ranking(ranking, color_count, 3, ranked, sizeof(ranked));
    int written = snprintf(
        out, capacity,
        "OK REPORT status=%s size=%d colors=%d moves_left=%" PRId64
        " score=%" PRId64 " cleared=%" PRId64 " target=%" PRId64
        " mean_x100=%" PRId64 " median=%" PRId64 " p90=%" PRId64
        " span=%" PRId64 " max_combo=%" PRId64 " top=%s",
        dom_status_text(reg->status), reg->board.size, color_count,
        reg->moves_left, reg->score, reg->cleared, reg->target,
        mean, srch_median(counts, color_count),
        srch_percentile(counts, color_count, 90), maximum - minimum,
        reg->max_combo, ranked);
    if (written < 0 || (size_t)written >= capacity) {
        return ST_MEM;
    }
    return ST_OK;
}
