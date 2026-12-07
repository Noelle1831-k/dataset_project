#include "common.h"

static int by_score(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

void met_output_add(Output *out, const char *line) {
    if (out->count >= MAX_OUTPUT_LINES) return;
    strncpy(out->lines[out->count], line, MAX_OUTPUT_COL - 1);
    out->lines[out->count][MAX_OUTPUT_COL - 1] = '\0';
    out->count += 1;
}

static int64_t mean_score(const int64_t *values, int count) {
    if (count == 0) return 0;
    int64_t total = 0;
    for (int i = 0; i < count; i += 1) total += values[i];
    return total / count;
}

static int64_t median_score(const int64_t *values, int count) {
    if (count == 0) return 0;
    const int middle = count / 2;
    if (count % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

static int64_t percentile90(const int64_t *values, int count) {
    if (count == 0) return 0;
    int index = (90 * count + 99) / 100 - 1;
    if (index < 0) index = 0;
    if (index >= count) index = count - 1;
    return values[index];
}

StatusCode met_render(const Registry *reg, Output *out) {
    ThreatRecord ordered[MAX_RECORDS];
    int64_t scores[MAX_RECORDS];
    const int count = reg_copy_ordered(reg, ordered);
    for (int i = 0; i < count; i += 1) scores[i] = ordered[i].score;
    qsort(scores, (size_t)count, sizeof(int64_t), by_score);

    char line[MAX_OUTPUT_COL];
    const int64_t minimum = count == 0 ? 0 : scores[0];
    const int64_t maximum = count == 0 ? 0 : scores[count - 1];
    snprintf(line, sizeof(line),
             "REPORT count=%d mean_score=%" PRId64
             " median_score=%" PRId64 " p90_score=%" PRId64
             " min_score=%" PRId64 " max_score=%" PRId64,
             count, mean_score(scores, count), median_score(scores, count),
             percentile90(scores, count), minimum, maximum);
    met_output_add(out, line);

    int used = snprintf(line, sizeof(line), "VERDICT");
    for (int i = 0; VERDICT_VALUES[i] != NULL; i += 1) {
        used += snprintf(line + used, (size_t)(MAX_OUTPUT_COL - used),
                         " %s=%d", VERDICT_VALUES[i], reg->verdict_counts[i]);
    }
    met_output_add(out, line);

    used = snprintf(line, sizeof(line), "KIND");
    for (int i = 0; KIND_VALUES[i] != NULL; i += 1) {
        used += snprintf(line + used, (size_t)(MAX_OUTPUT_COL - used),
                         " %s=%d", KIND_VALUES[i], reg->kind_counts[i]);
    }
    met_output_add(out, line);

    int critical = 0;
    for (int i = 0; i < count; i += 1) {
        if (scores[i] >= 8000) critical += 1;
    }
    snprintf(line, sizeof(line), "ALERT total=%" PRId64 " critical=%d",
             reg->alerts, critical);
    met_output_add(out, line);
    return ST_OK;
}
