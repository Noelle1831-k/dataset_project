#include "common.h"

static int compare_score(const void *left, const void *right) {
    const i64 a = *(const i64 *)left;
    const i64 b = *(const i64 *)right;
    return (a > b) - (a < b);
}

static i64 median_value(const i64 *scores, int count) {
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return scores[count / 2];
    }
    return (scores[count / 2 - 1] + scores[count / 2]) / 2;
}

static i64 percentile_value(const i64 *scores, int count) {
    if (count == 0) {
        return 0;
    }
    const int rank = (9 * count + 9) / 10;
    return scores[rank - 1];
}

bool met_summary(Registry *reg, char *out, size_t cap) {
    Frame view[REG_CAP];
    i64 scores[REG_CAP];
    reg_view(reg, view);
    i64 total_score = 0;
    i64 total_width = 0;
    i64 total_border = 0;
    for (int index = 0; index < reg->count; index++) {
        scores[index] = dom_score(&view[index]);
        total_score += scores[index];
        total_width += view[index].width;
        total_border += view[index].border;
    }
    qsort(scores, (size_t)reg->count, sizeof(i64), compare_score);
    const i64 n = (i64)reg->count;
    const i64 mean = n == 0 ? 0 : total_score / n;
    const i64 minimum = n == 0 ? 0 : scores[0];
    const i64 maximum = n == 0 ? 0 : scores[reg->count - 1];
    snprintf(out, cap,
        "REPORT frames=%" PRId64 " total_score=%" PRId64 " mean=%" PRId64
        " median=%" PRId64 " p90=%" PRId64 " min=%" PRId64 " max=%" PRId64
        " total_width=%" PRId64 " total_border=%" PRId64,
        n, total_score, mean, median_value(scores, reg->count),
        percentile_value(scores, reg->count), minimum, maximum,
        total_width, total_border);
    return true;
}

void met_detail(const Frame *frame, i64 revision, char *out, size_t cap) {
    snprintf(out, cap,
        "REPORT %s style=%s width=%d border=%d effect=%s score=%" PRId64
        " rev=%" PRId64,
        frame->id, DOM_STYLES[(int)frame->style], frame->width, frame->border,
        DOM_EFFECTS[(int)frame->effect], dom_score(frame), revision);
}
