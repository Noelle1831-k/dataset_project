#include "common.h"

void res_fail(Result *result, const char *code) {
    result->ok = false;
    result->count = 0;
    snprintf(result->lines[result->count++], RESULT_LINE_SIZE, "ERR %s", code);
}

bool res_add(Result *result, const char *line) {
    if (result->count >= RESULT_MAX_LINES) {
        return false;
    }
    snprintf(result->lines[result->count++], RESULT_LINE_SIZE, "%s", line);
    return true;
}

void met_format_job(const Job *job, char *buffer, size_t size) {
    char progress[64];
    dom_progress_text(job, progress, sizeof(progress));
    snprintf(buffer, size,
             "JOB id=%s lang=%s status=%s progress=%s quality=%" PRId64 " score=%" PRId64,
             job->id, job->lang, job->status, progress, job->quality, dom_score_of(job));
}

static int met_int_compare(const void *left, const void *right) {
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

static int64_t *met_copy_sorted(const int64_t *values, size_t count) {
    if (count == 0) {
        return NULL;
    }
    int64_t *copy = malloc(count * sizeof(int64_t));
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, values, count * sizeof(int64_t));
    qsort(copy, count, sizeof(int64_t), met_int_compare);
    return copy;
}

int64_t met_mean_int(const int64_t *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    int64_t total = 0;
    for (size_t index = 0; index < count; index++) {
        total += values[index];
    }
    return total / (int64_t)count;
}

int64_t met_median_int(const int64_t *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    int64_t *ordered = met_copy_sorted(values, count);
    if (ordered == NULL) {
        return 0;
    }
    size_t middle = count / 2;
    int64_t result = count % 2 == 1
        ? ordered[middle]
        : (ordered[middle - 1] + ordered[middle]) / 2;
    free(ordered);
    return result;
}

int64_t met_percentile_int(const int64_t *values, size_t count, int percent) {
    if (count == 0) {
        return 0;
    }
    int64_t *ordered = met_copy_sorted(values, count);
    if (ordered == NULL) {
        return 0;
    }
    size_t index = (count - 1) * (size_t)percent / 100;
    int64_t result = ordered[index];
    free(ordered);
    return result;
}

static int met_score_compare(const void *left, const void *right) {
    const Job *a = (const Job *)left;
    const Job *b = (const Job *)right;
    int64_t left_score = dom_score_of(a);
    int64_t right_score = dom_score_of(b);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

StatusCode met_evaluate(Registry *registry, Result *result) {
    size_t count = 0;
    Job *jobs = reg_values(registry, &count);
    int64_t *qualities = NULL;
    int64_t *scores = NULL;
    if (count > 0) {
        qualities = malloc(count * sizeof(int64_t));
        scores = malloc(count * sizeof(int64_t));
        if (qualities == NULL || scores == NULL) {
            free(jobs);
            free(qualities);
            free(scores);
            res_fail(result, "STATE");
            return ST_STATE;
        }
    }
    for (size_t index = 0; index < count; index++) {
        qualities[index] = jobs[index].quality;
        scores[index] = dom_score_of(&jobs[index]);
    }
    int64_t total = 0;
    int64_t translated = 0;
    reg_totals(registry, &total, &translated);
    int64_t coverage = total == 0 ? 0 : translated * 10000 / total;
    int64_t median = met_median_int(qualities, count);
    int64_t outliers = 0;
    for (size_t index = 0; index < count; index++) {
        if (qualities[index] > median + 2500) {
            outliers++;
        }
    }
    int64_t counts[6];
    reg_status_counts(registry, counts);
    char line[RESULT_LINE_SIZE];
    snprintf(line, sizeof(line),
             "REPORT jobs=%zu active=%" PRId64 " finalized=%" PRId64
             " coverage_bps=%" PRId64 " avg_quality=%" PRId64
             " median_quality=%" PRId64 " p90_quality=%" PRId64
             " mean_score=%" PRId64 " outliers=%" PRId64,
             count, counts[1], counts[5], coverage,
             met_mean_int(qualities, count), median,
             met_percentile_int(qualities, count, 90),
             met_mean_int(scores, count), outliers);
    res_add(result, line);
    if (count > 0) {
        qsort(jobs, count, sizeof(Job), met_score_compare);
        snprintf(line, sizeof(line), "TOP id=%s score=%" PRId64,
                 jobs[0].id, dom_score_of(&jobs[0]));
    } else {
        snprintf(line, sizeof(line), "TOP id=NONE score=0");
    }
    res_add(result, line);
    free(jobs);
    free(qualities);
    free(scores);
    return ST_OK;
}
