#include "common.h"

static int cmp_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

int64_t met_mean(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        total += values[i];
    }
    return total / count;
}

int64_t met_median(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t *copy = malloc(sizeof(int64_t) * (size_t)count);
    if (copy == NULL) {
        return 0;
    }
    memcpy(copy, values, sizeof(int64_t) * (size_t)count);
    qsort(copy, (size_t)count, sizeof(int64_t), cmp_i64);
    int64_t result;
    if (count % 2 == 1) {
        result = copy[count / 2];
    } else {
        result = (copy[count / 2 - 1] + copy[count / 2]) / 2;
    }
    free(copy);
    return result;
}

const char *met_band(int64_t score) {
    if (score >= 800) {
        return "strong";
    }
    if (score >= 500) {
        return "steady";
    }
    if (score >= 250) {
        return "guarded";
    }
    return "critical";
}

void met_report(const Patient *patient, char *out, size_t cap) {
    int64_t score = patient_score(patient);
    snprintf(out, cap,
             "REPORT id=%s status=%s plan=%s score=%" PRId64
             " adherence_bps=%" PRId64 " milestones=%d last_kind=%s trend=%s band=%s",
             patient->pid, patient->status, patient->plan, score,
             patient_adherence(patient), patient->milestone_count,
             patient_last_kind(patient), patient_trend(patient), met_band(score));
}

void met_row(const Patient *patient, char *out, size_t cap) {
    snprintf(out, cap,
             "ROW id=%s status=%s plan=%s score=%" PRId64
             " adherence_bps=%" PRId64 " milestones=%d",
             patient->pid, patient->status, patient->plan,
             patient_score(patient), patient_adherence(patient),
             patient->milestone_count);
}

void met_filter_header(int count, int64_t mean, int64_t median, int64_t maximum,
                       char *out, size_t cap) {
    snprintf(out, cap,
             "FILTER count=%d mean=%" PRId64 " median=%" PRId64 " max=%" PRId64,
             count, mean, median, maximum);
}

void met_leaderboard_header(int count, int64_t mean, char *out, size_t cap) {
    snprintf(out, cap, "LEADERBOARD count=%d mean=%" PRId64, count, mean);
}

void met_rank_line(int position, const Patient *patient, char *out, size_t cap) {
    int64_t score = patient_score(patient);
    snprintf(out, cap, "RANK %d %s %" PRId64 " %s",
             position, patient->pid, score, met_band(score));
}
