#include "common.h"

static int met_compare(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

long long met_mean(const long long *values, int count) {
    long long total = 0;
    for (int i = 0; i < count; i++) {
        total += values[i];
    }
    return count == 0 ? 0 : total / count;
}

long long met_median(const long long *values, int count) {
    if (count == 0) {
        return 0;
    }
    long long *ordered = malloc((size_t)count * sizeof(long long));
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, values, (size_t)count * sizeof(long long));
    qsort(ordered, (size_t)count, sizeof(long long), met_compare);
    long long result;
    if (count % 2 == 1) {
        result = ordered[count / 2];
    } else {
        result = (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
    }
    free(ordered);
    return result;
}

long long met_percentile90(const long long *values, int count) {
    if (count == 0) {
        return 0;
    }
    long long *ordered = malloc((size_t)count * sizeof(long long));
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, values, (size_t)count * sizeof(long long));
    qsort(ordered, (size_t)count, sizeof(long long), met_compare);
    long long index = ((long long)count * 9 + 9) / 10 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= count) {
        index = count - 1;
    }
    long long result = ordered[index];
    free(ordered);
    return result;
}

void met_report(const Registry *reg, char *header, char *score_line) {
    int counts[4];
    reg_counts(reg, counts);
    int count = reg_size(reg);
    int capacity = count > 0 ? count : 1;
    long long *scores = malloc((size_t)capacity * sizeof(long long));
    if (scores == NULL) {
        count = 0;
    } else {
        reg_all_scores(reg, scores);
    }
    long long minimum = 0;
    long long maximum = 0;
    if (count > 0) {
        minimum = scores[0];
        maximum = scores[0];
        for (int i = 1; i < count; i++) {
            if (scores[i] < minimum) {
                minimum = scores[i];
            }
            if (scores[i] > maximum) {
                maximum = scores[i];
            }
        }
    }
    snprintf(header, MAX_LINE,
             "REPORT total=%d open=%d triaged=%d resolved=%d suppressed=%d alerts=%lld",
             count, counts[0], counts[1], counts[2], counts[3],
             reg_alerts(reg));
    snprintf(score_line, MAX_LINE,
             "SCORE mean=%lld median=%lld p90=%lld min=%lld max=%lld",
             met_mean(scores, count), met_median(scores, count),
             met_percentile90(scores, count), minimum, maximum);
    free(scores);
}

void met_row(const Finding *finding, char *line) {
    snprintf(line, MAX_LINE,
             "ROW id=%s asset=%s category=%s severity=%lld confidence=%lld "
             "score=%lld status=%s alert=%lld",
             finding->id, finding->asset, finding->category,
             finding->severity, finding->confidence, finding->score,
             finding->status, finding->alert);
}
