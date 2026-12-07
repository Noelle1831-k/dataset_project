#include "common.h"

static int met_compare(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int64_t mean_value(const int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    int64_t total = 0;
    for (int i = 0; i < count; i++) {
        total += values[i];
    }
    return total / count;
}

static int64_t median_value(int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), met_compare);
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static int64_t nearest_rank(int64_t *values, int count, int percentile) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), met_compare);
    int index = ((count - 1) * percentile) / 100;
    return values[index];
}

void met_evaluate(const Player *players, int count, Metrics *metrics) {
    memset(metrics, 0, sizeof(*metrics));
    metrics->roster = count;
    if (count == 0) {
        return;
    }
    int64_t skills[TR_MAX_PLAYERS];
    int64_t scores[TR_MAX_PLAYERS];
    for (int i = 0; i < count; i++) {
        skills[i] = players[i].skill;
        scores[i] = players[i].score;
        if (players[i].score >= 80) {
            metrics->elite++;
        }
    }
    metrics->avg_skill = mean_value(skills, count);
    metrics->median_skill = median_value(skills, count);
    metrics->p90_skill = nearest_rank(skills, count, 90);
    metrics->avg_score = mean_value(scores, count);
    metrics->top_score = scores[0];
    for (int i = 1; i < count; i++) {
        if (scores[i] > metrics->top_score) {
            metrics->top_score = scores[i];
        }
    }
}

void met_render(const Metrics *metrics, int64_t budget, int64_t slots,
                char *out, size_t cap) {
    snprintf(out, cap,
             "OK REPORT roster=%" PRId64 " slots=%" PRId64 " budget=%" PRId64
             " avg_skill=%" PRId64 " median_skill=%" PRId64
             " p90_skill=%" PRId64 " avg_score=%" PRId64
             " top_score=%" PRId64 " elite=%" PRId64,
             metrics->roster, slots, budget, metrics->avg_skill,
             metrics->median_skill, metrics->p90_skill, metrics->avg_score,
             metrics->top_score, metrics->elite);
}
