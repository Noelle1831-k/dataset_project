#include "common.h"

static int compare_ints(const void *left, const void *right) {
    const int a = *(const int *)left;
    const int b = *(const int *)right;
    return (a > b) - (a < b);
}

static void append_line(Output *out, const char *line) {
    if (out->count < OUTPUT_LINES) {
        snprintf(out->lines[out->count], OUTPUT_LEN, "%s", line);
        ++out->count;
    }
}

void met_report(const Color *colors, size_t count, Output *out) {
    int role_counts[5] = {0, 0, 0, 0, 0};
    int *lums = NULL;
    int64_t score_total = 0;
    if (count > 0) {
        lums = (int *)malloc(sizeof(int) * count);
    }
    for (size_t index = 0; index < count; ++index) {
        for (int role = 0; role < 5; ++role) {
            if (strcmp(colors[index].role, dom_role_name(role)) == 0) {
                role_counts[role] += 1;
                break;
            }
        }
        if (lums != NULL) {
            lums[index] = colors[index].lum;
        }
        score_total += colors[index].score;
    }
    out->count = 0;
    char line[OUTPUT_LEN];
    snprintf(line, sizeof(line), "COUNT %zu", count);
    append_line(out, line);
    for (int role = 0; role < 5; ++role) {
        snprintf(line, sizeof(line), "ROLE %s %d", dom_role_name(role), role_counts[role]);
        append_line(out, line);
    }
    int average = 0;
    int median = 0;
    int p90 = 0;
    int minimum = 0;
    int maximum = 0;
    if (lums != NULL) {
        qsort(lums, count, sizeof(int), compare_ints);
        int64_t sum = 0;
        for (size_t index = 0; index < count; ++index) {
            sum += lums[index];
        }
        average = (int)(sum / (int64_t)count);
        const size_t middle = count / 2;
        median = (count % 2 == 1) ? lums[middle] : (lums[middle - 1] + lums[middle]) / 2;
        size_t p90_index = (count * 9) / 10;
        if (p90_index >= count) {
            p90_index = count - 1;
        }
        p90 = lums[p90_index];
        minimum = lums[0];
        maximum = lums[count - 1];
    }
    snprintf(line, sizeof(line), "AVG_LUM %d", average);
    append_line(out, line);
    snprintf(line, sizeof(line), "MEDIAN_LUM %d", median);
    append_line(out, line);
    snprintf(line, sizeof(line), "P90_LUM %d", p90);
    append_line(out, line);
    snprintf(line, sizeof(line), "MIN_LUM %d", minimum);
    append_line(out, line);
    snprintf(line, sizeof(line), "MAX_LUM %d", maximum);
    append_line(out, line);
    const int score_average = (count == 0) ? 0 : (int)(score_total / (int64_t)count);
    snprintf(line, sizeof(line), "AVG_SCORE %d", score_average);
    append_line(out, line);
    free(lums);
}
