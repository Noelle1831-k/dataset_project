#include "common.h"

static int compare_i64(const void *left, const void *right)
{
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

void resp_add(Response *response, const char *line)
{
    if (response->count >= MAX_RESPONSE_LINES) {
        return;
    }
    snprintf(response->lines[response->count], MAX_LINE, "%s", line);
    response->count += 1;
}

int64_t met_mean(const int64_t *values, int count)
{
    int64_t total = 0;
    int i;
    if (count <= 0) {
        return 0;
    }
    for (i = 0; i < count; ++i) {
        total += values[i];
    }
    return total / count;
}

int64_t met_median(const int64_t *values, int count)
{
    int64_t *ordered;
    int64_t result;
    const int middle = count / 2;
    if (count <= 0) {
        return 0;
    }
    ordered = (int64_t *)malloc((size_t)count * sizeof(int64_t));
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, values, (size_t)count * sizeof(int64_t));
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_i64);
    if (count % 2 == 1) {
        result = ordered[middle];
    } else {
        result = (ordered[middle - 1] + ordered[middle]) / 2;
    }
    free(ordered);
    return result;
}

int64_t met_percentile(const int64_t *values, int count, int64_t percent)
{
    int64_t *ordered;
    int64_t rank;
    int index;
    int64_t result;
    if (count <= 0) {
        return 0;
    }
    ordered = (int64_t *)malloc((size_t)count * sizeof(int64_t));
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, values, (size_t)count * sizeof(int64_t));
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_i64);
    rank = ((int64_t)count * percent + 99) / 100;
    index = (int)(rank - 1);
    if (index < 0) {
        index = 0;
    }
    if (index >= count) {
        index = count - 1;
    }
    result = ordered[index];
    free(ordered);
    return result;
}

void met_snapshot(const Segment *segments, int count, MetricsSnapshot *out)
{
    int64_t scores[MAX_SEGMENTS];
    int64_t delays[MAX_SEGMENTS];
    int i;
    out->segments = count;
    out->total_volume = 0;
    for (i = 0; i < count; ++i) {
        scores[i] = dom_congestion_bps(&segments[i], 1);
        delays[i] = dom_delay_sec(&segments[i], 1);
        out->total_volume += segments[i].volume_vph;
    }
    out->mean_congestion = met_mean(scores, count);
    out->median_congestion = met_median(scores, count);
    out->p90_congestion = met_percentile(scores, count, 90);
    out->mean_delay = met_mean(delays, count);
}

void met_format_report(Response *response, const Segment *all_segments,
                       int all_count, int matched, const Segment *shown,
                       int shown_count)
{
    MetricsSnapshot summary;
    char line[MAX_LINE];
    int i;
    met_snapshot(all_segments, all_count, &summary);
    snprintf(line, sizeof(line),
             "REPORT matched=%d shown=%d segments=%" PRId64
             " mean_congestion=%" PRId64 " median_congestion=%" PRId64
             " p90_congestion=%" PRId64 " mean_delay=%" PRId64
             " total_volume=%" PRId64,
             matched, shown_count, summary.segments, summary.mean_congestion,
             summary.median_congestion, summary.p90_congestion,
             summary.mean_delay, summary.total_volume);
    resp_add(response, line);
    for (i = 0; i < shown_count; ++i) {
        snprintf(line, sizeof(line),
                 "SEG id=%s status=%s from=%s to=%s volume=%" PRId64
                 " congestion_bps=%" PRId64 " delay_sec=%" PRId64
                 " length_m=%" PRId64,
                 shown[i].sid, dom_status_name(shown[i].status),
                 shown[i].origin, shown[i].dest, shown[i].volume_vph,
                 dom_congestion_bps(&shown[i], 1),
                 dom_delay_sec(&shown[i], 1), shown[i].length_m);
        resp_add(response, line);
    }
}
