#include "common.h"

static int cmp_i64(const void *left, const void *right) {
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

int64_t met_mean(const int64_t *scores, int count) {
    int i;
    int64_t total = 0;
    if (count <= 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        total += scores[i];
    }
    return total / (int64_t)count;
}

int64_t met_median(const int64_t *scores, int count) {
    int64_t *ordered;
    int64_t result;
    int mid;
    if (count <= 0) {
        return 0;
    }
    ordered = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, scores, sizeof(int64_t) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(int64_t), cmp_i64);
    mid = count / 2;
    if (count % 2 == 1) {
        result = ordered[mid];
    } else {
        result = (ordered[mid - 1] + ordered[mid]) / 2;
    }
    free(ordered);
    return result;
}

int64_t met_percentile(const int64_t *scores, int count, int64_t pct) {
    int64_t *ordered;
    int64_t index;
    int64_t result;
    if (count <= 0) {
        return 0;
    }
    ordered = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, scores, sizeof(int64_t) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(int64_t), cmp_i64);
    index = ((int64_t)count - 1) * pct / 100;
    if (index < 0) {
        index = 0;
    }
    if (index >= (int64_t)count) {
        index = (int64_t)count - 1;
    }
    result = ordered[index];
    free(ordered);
    return result;
}

void met_compute(const Registry *reg, ReportStats *stats) {
    int64_t scores[MAX_TRIPS];
    int count = reg->count;
    int i;
    memset(stats, 0, sizeof(ReportStats));
    for (i = 0; i < count; i++) {
        scores[i] = reg->trips[i].score;
    }
    stats->count = (int64_t)count;
    stats->dist_total = reg->dist_total;
    stats->mins_total = reg->mins_total;
    stats->budget_total = reg->budget_total;
    stats->burned = reg_closed_budget(reg);
    stats->score_mean = met_mean(scores, count);
    stats->score_median = met_median(scores, count);
    stats->score_p90 = met_percentile(scores, count, 90);
    if (count > 0) {
        stats->score_min = scores[0];
        stats->score_max = scores[0];
        for (i = 1; i < count; i++) {
            if (scores[i] < stats->score_min) {
                stats->score_min = scores[i];
            }
            if (scores[i] > stats->score_max) {
                stats->score_max = scores[i];
            }
        }
    }
}

void met_render_report(const ReportStats *stats, char *out, size_t cap) {
    snprintf(out, cap,
             "REPORT count=%" PRId64 " dist_total=%" PRId64 " mins_total=%" PRId64
             " budget_total=%" PRId64 " burned=%" PRId64 " score_mean=%" PRId64
             " score_median=%" PRId64 " score_p90=%" PRId64 " score_min=%" PRId64
             " score_max=%" PRId64,
             stats->count, stats->dist_total, stats->mins_total, stats->budget_total,
             stats->burned, stats->score_mean, stats->score_median, stats->score_p90,
             stats->score_min, stats->score_max);
}

void met_render_trip(const Trip *trip, char *out, size_t cap) {
    snprintf(out, cap,
             "TRIP id=%" PRId64 " name=%s route=%s dist=%" PRId64 " mins=%" PRId64
             " budget=%" PRId64 " status=%s score=%" PRId64,
             trip->id, trip->name, trip->route, trip->dist, trip->mins, trip->budget, trip->status,
             trip->score);
}

void met_render_rank(int64_t rank, const Trip *trip, char *out, size_t cap) {
    int64_t score = trip->score > MAX_BPS ? MAX_BPS : trip->score;
    snprintf(out, cap, "RANK rank=%" PRId64 " id=%" PRId64 " name=%s score=%" PRId64, rank,
             trip->id, trip->name, score);
}

void met_render_inspect(const Trip *trip, int depth, char *out, size_t cap) {
    char base[OUT_CAP];
    met_render_trip(trip, base, sizeof(base));
    snprintf(out, cap, "%s depth=%d", base, depth);
}
