#include "common.h"

static int met_compare_i64(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

void met_summarize(const Shape *shapes, int count, MetSummary *summary) {
    memset(summary, 0, sizeof(*summary));
    int64_t values[REG_MAX];
    summary->count = count;
    for (int i = 0; i < count; ++i) {
        const int64_t value = dom_area(&shapes[i]);
        values[i] = value;
        summary->sum += value;
        if (shapes[i].kind == KIND_RECT) {
            summary->rect++;
        } else if (shapes[i].kind == KIND_CIRCLE) {
            summary->circle++;
        } else {
            summary->polygon++;
        }
        if (strcmp(dom_status(&shapes[i]), "normal") != 0) {
            summary->alerts++;
        }
    }
    if (count == 0) {
        return;
    }
    qsort(values, (size_t)count, sizeof(int64_t), met_compare_i64);
    summary->mean = summary->sum / summary->count;
    if (count % 2 == 1) {
        summary->median = values[count / 2];
    } else {
        summary->median = (values[count / 2 - 1] + values[count / 2]) / 2;
    }
    summary->minimum = values[0];
    summary->maximum = values[count - 1];
}

void met_format_report(char out[OUT_LINE_MAX], const MetSummary *summary, int version) {
    snprintf(out, OUT_LINE_MAX,
             "REPORT count=%" PRId64 " sum=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " min=%" PRId64 " max=%" PRId64
             " rect=%" PRId64 " circle=%" PRId64 " polygon=%" PRId64
             " alerts=%" PRId64 " version=%d",
             summary->count, summary->sum, summary->mean, summary->median,
             summary->minimum, summary->maximum, summary->rect,
             summary->circle, summary->polygon, summary->alerts, version);
}

void met_format_shape(char out[OUT_LINE_MAX], const Shape *shape) {
    snprintf(out, OUT_LINE_MAX,
             "SHAPE id=%s type=%s x=%" PRId64 " y=%" PRId64
             " w=%" PRId64 " h=%" PRId64 " r=%" PRId64
             " sides=%d scale=%d rot=%d skew=%d distort=%d"
             " area=%" PRId64 " status=%s",
             shape->ident, dom_kind_name(shape->kind), shape->x, shape->y,
             shape->w, shape->h, shape->r, shape->sides, shape->scale,
             shape->rot, shape->skew, shape->distort, dom_area(shape),
             dom_status(shape));
}

void met_format_match(char out[OUT_LINE_MAX], const Shape *shape) {
    snprintf(out, OUT_LINE_MAX, "MATCH id=%s type=%s area=%" PRId64,
             shape->ident, dom_kind_name(shape->kind), dom_area(shape));
}

void met_format_top(char out[OUT_LINE_MAX], int rank, const Shape *shape) {
    snprintf(out, OUT_LINE_MAX, "TOP rank=%d id=%s area=%" PRId64,
             rank, shape->ident, dom_area(shape));
}
