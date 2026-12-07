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

int64_t met_score(const Athlete *athlete) {
    if (athlete->sample_count == 0) {
        return 0;
    }
    int64_t total = 0;
    for (int i = 0; i < athlete->sample_count; i += 1) {
        total += athlete->samples[i].accuracy;
    }
    return total / (int64_t)athlete->sample_count;
}

int met_angles(const Athlete *athlete, int64_t *values, int cap) {
    int count = athlete->sample_count < cap ? athlete->sample_count : cap;
    for (int i = 0; i < count; i += 1) {
        values[i] = athlete->samples[i].angle;
    }
    qsort(values, (size_t)count, sizeof(int64_t), cmp_i64);
    return count;
}

int64_t met_mean(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int i = 0; i < count; i += 1) {
        total += values[i];
    }
    return total / (int64_t)count;
}

int64_t met_median(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

int64_t met_percentile(const int64_t *values, int count, int percent) {
    if (count <= 0) {
        return 0;
    }
    int index = ((count - 1) * percent) / 100;
    return values[index];
}

int64_t met_spread(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    return values[count - 1] - values[0];
}

void met_stats(const Athlete *athlete, Stats *stats) {
    int64_t values[MAX_SAMPLES];
    int count = met_angles(athlete, values, MAX_SAMPLES);
    stats->samples = (int64_t)athlete->sample_count;
    stats->score = met_score(athlete);
    snprintf(stats->grade, sizeof(stats->grade), "%s", dom_grade_for(stats->score));
    dom_flags(athlete, stats->flags, sizeof(stats->flags));
    stats->mean = met_mean(values, count);
    stats->median = met_median(values, count);
    stats->p90 = met_percentile(values, count, 90);
    stats->min_value = count > 0 ? values[0] : 0;
    stats->max_value = count > 0 ? values[count - 1] : 0;
    stats->spread = met_spread(values, count);
}

void met_render_eval(const char *aid, const Stats *stats, char *out, size_t cap) {
    snprintf(out, cap,
             "OK EVAL id=%s samples=%" PRId64 " score=%" PRId64 " grade=%s flags=%s",
             aid, stats->samples, stats->score, stats->grade, stats->flags);
}

void met_render_report(const char *aid, const Stats *stats, char *out, size_t cap) {
    snprintf(out, cap,
             "OK REPORT id=%s samples=%" PRId64 " mean=%" PRId64 " median=%" PRId64
             " p90=%" PRId64 " min=%" PRId64 " max=%" PRId64 " spread=%" PRId64
             " score=%" PRId64 " grade=%s flags=%s",
             aid, stats->samples, stats->mean, stats->median, stats->p90,
             stats->min_value, stats->max_value, stats->spread,
             stats->score, stats->grade, stats->flags);
}

void met_render_row(const char *aid, const Stats *stats, char *out, size_t cap) {
    snprintf(out, cap, "ROW id=%s score=%" PRId64 " grade=%s", aid, stats->score, stats->grade);
}

void met_render_rank(int position, const char *aid, int64_t score, char *out, size_t cap) {
    snprintf(out, cap, "RANK %d id=%s score=%" PRId64, position, aid, score);
}
