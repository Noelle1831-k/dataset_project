#include "common.h"

static int compare_ints(const void *left_raw, const void *right_raw) {
    int left = *(const int *)left_raw;
    int right = *(const int *)right_raw;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

Aggregate met_aggregate(const int *values, int count) {
    Aggregate agg;
    memset(&agg, 0, sizeof(agg));
    agg.count = count;
    if (count == 0) {
        return agg;
    }
    int *sorted = (int *)malloc((size_t)count * sizeof(int));
    if (sorted == NULL) {
        return agg;
    }
    memcpy(sorted, values, (size_t)count * sizeof(int));
    qsort(sorted, (size_t)count, sizeof(int), compare_ints);
    int64_t total = 0;
    for (int index = 0; index < count; ++index) {
        total += sorted[index];
    }
    agg.total = total;
    agg.avg = total / count;
    if (count % 2 == 1) {
        agg.median = sorted[count / 2];
    } else {
        agg.median = (sorted[count / 2 - 1] + sorted[count / 2]) / 2;
    }
    agg.p95 = sorted[(95 * count + 99) / 100 - 1];
    int q1 = sorted[(count + 3) / 4 - 1];
    int q3 = sorted[(3 * count + 2) / 4 - 1];
    int64_t iqr = (int64_t)q3 - q1;
    int64_t low = (int64_t)q1 - (3 * iqr) / 2;
    int64_t high = (int64_t)q3 + (3 * iqr) / 2;
    for (int index = 0; index < count; ++index) {
        if ((int64_t)sorted[index] < low || (int64_t)sorted[index] > high) {
            agg.outliers += 1;
        }
    }
    agg.minimum = sorted[0];
    agg.maximum = sorted[count - 1];
    free(sorted);
    return agg;
}

void met_cue_line(char *buffer, size_t cap, const Track *track, const Cue *cue) {
    snprintf(buffer, cap,
             "CUE track=%s start=%" PRId64 " end=%" PRId64 " dur=%" PRId64
             " conf=%d size=%d color=%s text=%s",
             track->track_id, cue->start_ms, cue->end_ms, dom_duration(cue),
             cue->confidence, cue->size, cue->color, cue->text);
}

void met_summary_line(char *buffer, size_t cap, int tracks, int cues,
                      int64_t total_duration, const Aggregate *agg) {
    snprintf(buffer, cap,
             "OK REPORT tracks=%d cues=%d total_duration_ms=%" PRId64
             " avg_conf=%" PRId64 " median_conf=%" PRId64
             " p95_conf=%d outliers=%d",
             tracks, cues, total_duration, agg->avg, agg->median,
             agg->p95, agg->outliers);
}

void met_track_line(char *buffer, size_t cap, const Track *track, const Aggregate *agg) {
    snprintf(buffer, cap,
             "OK REPORT track=%s lang=%s duration_ms=%" PRId64
             " cues=%d total_duration_ms=%" PRId64
             " avg_conf=%" PRId64 " median_conf=%" PRId64
             " min_conf=%d max_conf=%d",
             track->track_id, track->lang, track->duration_ms, track->cue_count,
             dom_total_duration(track), agg->avg, agg->median,
             agg->minimum, agg->maximum);
}

void met_rank_line(char *buffer, size_t cap, int position, const Track *track) {
    snprintf(buffer, cap,
             "RANK pos=%d track=%s cues=%d avg_conf=%d total_duration_ms=%" PRId64,
             position, track->track_id, track->cue_count,
             dom_avg_conf(track), dom_total_duration(track));
}
