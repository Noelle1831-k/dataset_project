#include "common.h"

int64_t met_mean_floor(const int64_t *values, int count)
{
    int64_t total = 0;
    int index;
    if (count <= 0) {
        return 0;
    }
    for (index = 0; index < count; ++index) {
        total += values[index];
    }
    return total / count;
}

static int met_compare_i64(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : a > b ? 1 : 0;
}

int64_t met_median(const int64_t *values, int count)
{
    int64_t ordered[MAX_RECORDS];
    int middle;
    if (count <= 0) {
        return 0;
    }
    memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(int64_t), met_compare_i64);
    middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

int64_t met_percentile(const int64_t *values, int count, int percentile)
{
    int64_t ordered[MAX_RECORDS];
    int64_t rank;
    if (count <= 0) {
        return 0;
    }
    memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(int64_t), met_compare_i64);
    rank = ((int64_t)percentile * count + 99) / 100;
    if (rank < 1) {
        rank = 1;
    }
    if (rank > count) {
        rank = count;
    }
    return ordered[rank - 1];
}

Summary met_summarize(const Record *records, int count)
{
    Summary summary;
    int64_t durations[MAX_RECORDS];
    int64_t scores[MAX_RECORDS];
    int index;
    memset(&summary, 0, sizeof(summary));
    summary.count = count;
    if (count <= 0) {
        return summary;
    }
    for (index = 0; index < count; ++index) {
        durations[index] = records[index].duration;
        scores[index] = dom_score(&records[index]);
        summary.total_duration += records[index].duration;
        summary.actions += records[index].actions;
        summary.decisions += records[index].decisions;
    }
    summary.avg_duration = met_mean_floor(durations, count);
    summary.median_duration = met_median(durations, count);
    summary.p90_duration = met_percentile(durations, count, 90);
    summary.avg_score = met_mean_floor(scores, count);
    return summary;
}

const Record *met_best(const Record *records, int count)
{
    const Record *best;
    int index;
    if (count <= 0) {
        return NULL;
    }
    best = &records[0];
    for (index = 1; index < count; ++index) {
        int64_t score = dom_score(&records[index]);
        int64_t best_score = dom_score(best);
        if (score > best_score || (score == best_score && strcmp(records[index].id, best->id) < 0)) {
            best = &records[index];
        }
    }
    return best;
}

void met_render_report(const Record *records, int count,
                       char lines[][MAX_LINE_OUT], int *line_count)
{
    Summary summary = met_summarize(records, count);
    const Record *best;
    *line_count = 0;
    if (summary.count == 0) {
        snprintf(lines[0], MAX_LINE_OUT, "OK REPORT count=0");
        *line_count = 1;
        return;
    }
    snprintf(lines[0], MAX_LINE_OUT,
             "OK REPORT count=%" PRId64 " total_duration=%" PRId64
             " avg_duration=%" PRId64 " median_duration=%" PRId64
             " p90_duration=%" PRId64 " actions=%" PRId64
             " decisions=%" PRId64 " avg_score=%" PRId64,
             summary.count, summary.total_duration, summary.avg_duration,
             summary.median_duration, summary.p90_duration, summary.actions,
             summary.decisions, summary.avg_score);
    *line_count = 1;
    best = met_best(records, count);
    if (best != NULL) {
        snprintf(lines[1], MAX_LINE_OUT, "TOP id=%s score=%" PRId64,
                 best->id, dom_score(best));
        *line_count = 2;
    }
}
