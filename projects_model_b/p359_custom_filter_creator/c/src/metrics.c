#include "common.h"

static int compare_i64(const void *left, const void *right)
{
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

static int64_t percentile_nearest(const int64_t *ordered, int count, int percent)
{
    if (count <= 0) {
        return 0;
    }
    int64_t index = dom_idiv((int64_t)percent * count + 99, 100) - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= count) {
        index = count - 1;
    }
    return ordered[index];
}

void met_format_match(const Preset *preset, char *buffer, size_t size)
{
    snprintf(buffer, size, "MATCH id=%s score=%" PRId64, preset->id, dom_score_of(preset));
}

void met_format_error(const char *code, char *buffer, size_t size)
{
    snprintf(buffer, size, "ERR %s", code);
}

void met_summarise(Registry *reg, Outcome *out)
{
    if (reg_is_empty(reg)) {
        out->err = "EMPTY";
        return;
    }
    Preset *ordered[MAX_PRESETS];
    int count = reg_sorted(reg, ordered);
    int64_t scores[MAX_PRESETS];
    for (int index = 0; index < count; index++) {
        scores[index] = dom_score_of(ordered[index]);
    }
    qsort(scores, (size_t)count, sizeof(int64_t), compare_i64);
    int64_t total = 0;
    for (int index = 0; index < count; index++) {
        total += scores[index];
    }
    int64_t mean = dom_idiv(total, count);
    int64_t median = 0;
    int mid = count / 2;
    if (count % 2 == 1) {
        median = scores[mid];
    } else {
        median = dom_idiv(scores[mid - 1] + scores[mid], 2);
    }
    int64_t p95 = percentile_nearest(scores, count, 95);
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof(line),
             "STATS count=%d mean=%" PRId64 " median=%" PRId64 " p95=%" PRId64
             " min=%" PRId64 " max=%" PRId64,
             count, mean, median, p95, scores[0], scores[count - 1]);
    app_out_add(out, line);
}
