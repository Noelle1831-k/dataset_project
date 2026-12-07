#include "common.h"

static int compare_scores(const void *left, const void *right) {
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

void met_format_scene(char *buffer, size_t capacity, const char *prefix, const Scene *scene) {
    snprintf(buffer, capacity,
             "%s id=%s start=%" PRId64 " end=%" PRId64 " dur=%" PRId64
             " score=%" PRId64 " label=%s",
             prefix, scene->ident, scene->start, scene->end, scene->end - scene->start,
             scene->score, scene->label);
}

void met_print_scene(const char *prefix, const Scene *scene) {
    char buffer[256];
    met_format_scene(buffer, sizeof(buffer), prefix, scene);
    printf("%s\n", buffer);
}

int64_t met_median(const int64_t *scores, size_t count) {
    if (count == 0) {
        return 0;
    }
    size_t middle = count / 2;
    if (count % 2 == 1) {
        return scores[middle];
    }
    return (scores[middle - 1] + scores[middle]) / 2;
}

int64_t met_percentile_90(const int64_t *scores, size_t count) {
    if (count == 0) {
        return 0;
    }
    size_t index = (count * 9 + 9) / 10 - 1;
    return scores[index];
}

ReportStats met_summarize(const Scene *scenes, size_t count) {
    ReportStats stats;
    memset(&stats, 0, sizeof(stats));
    int64_t *scores = NULL;
    if (count > 0) {
        scores = (int64_t *)malloc(count * sizeof(int64_t));
    }
    int64_t total_score = 0;
    for (size_t index = 0; index < count; index++) {
        int64_t duration = scenes[index].end - scenes[index].start;
        stats.total_duration += duration;
        total_score += scenes[index].score;
        if (scores != NULL) {
            scores[index] = scenes[index].score;
        }
    }
    if (scores == NULL) {
        return stats;
    }
    qsort(scores, count, sizeof(int64_t), compare_scores);
    stats.count = (int64_t)count;
    stats.mean_score = total_score / stats.count;
    stats.median_score = met_median(scores, count);
    stats.p90_score = met_percentile_90(scores, count);
    for (size_t index = 0; index < count; index++) {
        int64_t distance = scores[index] >= stats.mean_score
                               ? scores[index] - stats.mean_score
                               : stats.mean_score - scores[index];
        if (distance >= 2000) {
            stats.outliers++;
        }
    }
    free(scores);
    return stats;
}

void met_print_report(const ReportStats *stats) {
    printf("REPORT count=%" PRId64 " total_duration=%" PRId64
           " mean_score=%" PRId64 " median_score=%" PRId64
           " p90_score=%" PRId64 " outliers=%" PRId64 "\n",
           stats->count, stats->total_duration, stats->mean_score, stats->median_score,
           stats->p90_score, stats->outliers);
}
