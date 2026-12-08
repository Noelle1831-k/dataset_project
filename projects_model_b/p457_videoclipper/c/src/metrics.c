#include "common.h"

static int compare_i64(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void met_summarize(const Clip *clips, int count, ReportSummary *summary) {
    memset(summary, 0, sizeof(ReportSummary));
    summary->count = count;
    if (count == 0) {
        return;
    }
    int64_t *lengths = (int64_t *)malloc((size_t)count * sizeof(int64_t));
    if (lengths == NULL) {
        return;
    }
    int64_t total_score = 0;
    for (int index = 0; index < count; ++index) {
        lengths[index] = dom_length_ms(&clips[index]);
        summary->total_len += lengths[index];
        total_score += clips[index].score_bp;
        if (dom_is_long(&clips[index])) {
            summary->long_clips += 1;
        }
    }
    qsort(lengths, (size_t)count, sizeof(int64_t), compare_i64);
    summary->mean_len = summary->total_len / count;
    if (count % 2 == 1) {
        summary->median_len = lengths[count / 2];
    } else {
        summary->median_len =
            (lengths[count / 2 - 1] + lengths[count / 2]) / 2;
    }
    summary->p90_len = lengths[((count - 1) * 90) / 100];
    summary->min_len = lengths[0];
    summary->max_len = lengths[count - 1];
    summary->avg_score = total_score / count;
    free(lengths);
}

int met_report(const Clip *clips, int count,
               char (*lines)[VC_LINE_MAX], int line_cap) {
    if (line_cap < 1) {
        return 0;
    }
    ReportSummary summary;
    met_summarize(clips, count, &summary);
    snprintf(lines[0], VC_LINE_MAX,
             "OK REPORT count=%d total_len=%" PRId64
             " mean_len=%" PRId64 " median_len=%" PRId64
             " p90_len=%" PRId64 " min_len=%" PRId64
             " max_len=%" PRId64 " avg_score=%" PRId64
             " long_clips=%" PRId64,
             summary.count, summary.total_len, summary.mean_len,
             summary.median_len, summary.p90_len, summary.min_len,
             summary.max_len, summary.avg_score, summary.long_clips);
    return 1;
}

int met_filter(const Clip *rows, int shown, int total,
               char (*lines)[VC_LINE_MAX], int line_cap) {
    if (line_cap < 1) {
        return 0;
    }
    snprintf(lines[0], VC_LINE_MAX, "OK FILTER total=%d shown=%d",
             total, shown);
    int written = 1;
    for (int index = 0; index < shown && written < line_cap; ++index) {
        const Clip *clip = &rows[index];
        snprintf(lines[written], VC_LINE_MAX,
                 "CLIP id=%s source=%s start=%" PRId64 " end=%" PRId64
                 " len=%" PRId64 " priority=%d score=%" PRId64,
                 clip->id, clip->source, clip->start_ms, clip->end_ms,
                 dom_length_ms(clip), clip->priority, clip->score_bp);
        written += 1;
    }
    return written;
}

int met_inspect(const Clip *clip, int revision,
                char (*lines)[VC_LINE_MAX], int line_cap) {
    if (line_cap < 1) {
        return 0;
    }
    snprintf(lines[0], VC_LINE_MAX,
             "OK INSPECT id=%s source=%s start=%" PRId64 " end=%" PRId64
             " len=%" PRId64 " priority=%d score=%" PRId64 " rev=%d",
             clip->id, clip->source, clip->start_ms, clip->end_ms,
             dom_length_ms(clip), clip->priority, clip->score_bp, revision);
    return 1;
}
