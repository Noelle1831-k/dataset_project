#include "common.h"
#include <stdarg.h>

static int compare_scores(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : a > b ? 1 : 0;
}

void met_add(Output *out, const char *format, ...) {
    if (out->count >= MAX_OUT_LINES) return;
    va_list args;
    va_start(args, format);
    vsnprintf(out->lines[out->count], OUT_LINE, format, args);
    va_end(args);
    out->count += 1;
}

static void ordered(const int64_t *values, int count, int64_t *copy) {
    for (int index = 0; index < count; ++index) copy[index] = values[index];
    qsort(copy, (size_t)count, sizeof(int64_t), compare_scores);
}

int64_t met_mean(const int64_t *values, int count) {
    if (count <= 0) return 0;
    int64_t total = 0;
    for (int index = 0; index < count; ++index) total += values[index];
    return total / count;
}

int64_t met_median(const int64_t *values, int count) {
    if (count <= 0) return 0;
    int64_t copy[MAX_CHARS];
    ordered(values, count, copy);
    int middle = count / 2;
    if (count % 2 == 1) return copy[middle];
    return (copy[middle - 1] + copy[middle]) / 2;
}

int64_t met_percentile(const int64_t *values, int count, int percent) {
    if (count <= 0) return 0;
    int64_t copy[MAX_CHARS];
    ordered(values, count, copy);
    int64_t rank = ((int64_t)percent * count + 99) / 100;
    if (rank < 1) rank = 1;
    if (rank > count) rank = count;
    return copy[rank - 1];
}

int64_t met_maximum(const int64_t *values, int count) {
    if (count <= 0) return 0;
    int64_t maximum = values[0];
    for (int index = 1; index < count; ++index) {
        if (values[index] > maximum) maximum = values[index];
    }
    return maximum;
}

int64_t met_minimum(const int64_t *values, int count) {
    if (count <= 0) return 0;
    int64_t minimum = values[0];
    for (int index = 1; index < count; ++index) {
        if (values[index] < minimum) minimum = values[index];
    }
    return minimum;
}

void met_report_header(Output *out, int count, const int64_t *scores, int score_count) {
    met_add(out, "OK REPORT count=%d mean=%" PRId64 " median=%" PRId64
            " p90=%" PRId64 " min=%" PRId64 " max=%" PRId64, count,
            met_mean(scores, score_count), met_median(scores, score_count),
            met_percentile(scores, score_count, 90), met_minimum(scores, score_count),
            met_maximum(scores, score_count));
}

void met_rank_line(Output *out, int rank, const Character *character) {
    met_add(out, "RANK rank=%d id=%s score=%" PRId64 " level=%" PRId64 " name=%s",
            rank, character->id, dom_score(character), character->level, character->name);
}
