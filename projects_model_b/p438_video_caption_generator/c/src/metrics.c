#include "common.h"

int64_t met_mean(const int64_t *values, int count) {
    if (count == 0) return 0;
    int64_t total = 0;
    for (int index = 0; index < count; ++index) total += values[index];
    return total / count;
}

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

int64_t met_median(const int64_t *values, int count) {
    if (count == 0) return 0;
    int64_t *copy = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
    if (copy == NULL) return 0;
    memcpy(copy, values, sizeof(int64_t) * (size_t)count);
    qsort(copy, (size_t)count, sizeof(int64_t), compare_i64);
    int64_t result;
    if (count % 2 == 1) {
        result = copy[count / 2];
    } else {
        result = (copy[count / 2 - 1] + copy[count / 2]) / 2;
    }
    free(copy);
    return result;
}

int64_t met_percentile(const int64_t *values, int count, int64_t percent) {
    if (count == 0) return 0;
    int64_t *copy = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
    if (copy == NULL) return 0;
    memcpy(copy, values, sizeof(int64_t) * (size_t)count);
    qsort(copy, (size_t)count, sizeof(int64_t), compare_i64);
    int64_t rank = (percent * count + 99) / 100;
    if (rank < 1) rank = 1;
    if (rank > count) rank = count;
    int64_t result = copy[rank - 1];
    free(copy);
    return result;
}

void met_summary(const Video *const *videos, int count, MetSummary *summary) {
    int64_t *coverages = NULL;
    if (count > 0) {
        coverages = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
        if (coverages == NULL) {
            summary->count = count;
            summary->mean_cov_bp = 0;
            summary->median_cov_bp = 0;
            return;
        }
    }
    for (int index = 0; index < count; ++index) {
        coverages[index] = dom_coverage_bp(videos[index]);
    }
    summary->count = count;
    summary->mean_cov_bp = met_mean(coverages, count);
    summary->median_cov_bp = met_median(coverages, count);
    free(coverages);
}

void met_report_line(const Video *video, char *buffer, size_t size) {
    const Video *const one[1] = {video};
    MetSummary summary;
    met_summary(one, 1, &summary);
    snprintf(buffer, size,
             "REPORT vid=%s dur_ms=%" PRId64 " cues=%d cov_bp=%" PRId64
             " chars=%" PRId64 " gaps=%" PRId64,
             video->vid, video->dur_ms, video->cue_count, summary.mean_cov_bp,
             dom_chars(video), dom_gaps(video));
}

void met_rank_line(int64_t position, const Video *video, char *buffer, size_t size) {
    snprintf(buffer, size,
             "RANK %" PRId64 " vid=%s cues=%d cov_bp=%" PRId64 " chars=%" PRId64,
             position, video->vid, video->cue_count, dom_coverage_bp(video),
             dom_chars(video));
}

void met_error_line(const char *code, char *buffer, size_t size) {
    snprintf(buffer, size, "ERR %s", code);
}
