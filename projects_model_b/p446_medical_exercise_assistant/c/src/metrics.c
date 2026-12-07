#include "common.h"

static int met_compare(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

bool met_summarize(const Registry *reg, const char *patient, Stats *stats) {
    memset(stats, 0, sizeof(*stats));
    const Enrollment *plan = reg_get_plan(reg, patient);
    if (plan == NULL) return false;
    stats->found = true;
    int64_t count = reg_patient_sessions(reg, patient);
    if (count == 0) { stats->empty = true; return true; }
    int64_t *reps = malloc((size_t)count * sizeof(int64_t));
    if (reps == NULL) { stats->empty = true; return true; }
    int64_t completion_total = 0, adherence_total = 0, pain_total = 0, outliers = 0;
    size_t used = 0;
    for (size_t index = 0; index < reg->sessions_len; ++index) {
        const Session *item = &reg->sessions[index];
        if (strcmp(item->patient, patient) != 0) continue;
        int64_t completion = (item->reps * 10000) / plan->goal;
        if (completion > 10000) completion = 10000;
        completion_total += completion;
        adherence_total += item->adherence;
        pain_total += item->pain * 10;
        reps[used++] = item->reps;
        if (item->reps > plan->goal * 2) outliers += 1;
    }
    stats->sessions = count;
    stats->completion_bp = completion_total / count;
    stats->completion = stats->completion_bp / 100;
    stats->adherence = adherence_total / count;
    stats->pain_tenths = pain_total / count;
    stats->outliers = outliers;
    qsort(reps, (size_t)count, sizeof(int64_t), met_compare);
    if (count % 2 == 1) {
        stats->median_reps = reps[count / 2];
    } else {
        stats->median_reps = (reps[count / 2 - 1] + reps[count / 2]) / 2;
    }
    int64_t rank_index = (90 * count + 99) / 100 - 1;
    if (rank_index < 0) rank_index = 0;
    stats->p90_reps = reps[rank_index];
    int64_t pain_quality = 100 - stats->pain_tenths;
    if (pain_quality < 0) pain_quality = 0;
    stats->score = (stats->completion * 55 + stats->adherence * 35 +
        pain_quality * 10) / 100;
    free(reps);
    return true;
}

void met_format_patient(char *out, size_t cap, const char *patient,
        const Stats *stats, int alerts) {
    snprintf(out, cap, "REPORT patient=%s sessions=%" PRId64
        " completion=%" PRId64 " adherence=%" PRId64 " pain_tenths=%" PRId64
        " median_reps=%" PRId64 " p90_reps=%" PRId64 " outliers=%" PRId64
        " score=%" PRId64 " alerts=%d", patient, stats->sessions,
        stats->completion, stats->adherence, stats->pain_tenths,
        stats->median_reps, stats->p90_reps, stats->outliers, stats->score, alerts);
}

void met_format_rank(char *out, size_t cap, int64_t position,
        const char *patient, const Stats *stats) {
    snprintf(out, cap, "RANK pos=%" PRId64 " patient=%s score=%" PRId64
        " sessions=%" PRId64 " adherence=%" PRId64, position, patient,
        stats->score, stats->sessions, stats->adherence);
}
