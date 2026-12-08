#include "common.h"

static int cmp_i64(const void *left, const void *right)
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

ScoreParts met_score_parts(const RunState *run)
{
    ScoreParts parts;
    int stars = 0;
    for (int i = 0; i < DOM_MAX_CELLS; i += 1) {
        if (run->collected[i] != 0) {
            stars += 1;
        }
    }
    parts.base = 100 * stars;
    parts.efficiency = 300 - 4 * run->ticks;
    if (parts.efficiency < 0) {
        parts.efficiency = 0;
    }
    parts.completion = run->status == DOM_CLEARED ? 200 : 0;
    parts.penalty = run->status == DOM_TRAPPED ? 150 : 0;
    parts.score = parts.base + parts.efficiency + parts.completion - parts.penalty;
    if (parts.score < 0) {
        parts.score = 0;
    }
    return parts;
}

int64_t met_median(const int64_t *values, int count)
{
    int64_t ordered[REG_MAX_RECORDS];
    int mid;
    if (count <= 0) {
        return 0;
    }
    memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(int64_t), cmp_i64);
    mid = count / 2;
    if (count % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

int64_t met_percentile(const int64_t *values, int count, int percent)
{
    int64_t ordered[REG_MAX_RECORDS];
    int index;
    if (count <= 0) {
        return 0;
    }
    memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(int64_t), cmp_i64);
    index = ((count - 1) * percent) / 100;
    return ordered[index];
}

void met_format_row(int rank, const Record *row, char *buf, size_t cap)
{
    snprintf(buf, cap, "%d id=%s score=%lld ticks=%lld moves=%lld stars=%lld",
             rank, row->id, (long long)row->score, (long long)row->ticks,
             (long long)row->moves, (long long)row->stars);
}

void lines_clear(LineBuf *buf)
{
    buf->count = 0;
}

void lines_add(LineBuf *buf, const char *fmt, ...)
{
    va_list args;
    if (buf->count >= OUT_MAX_LINES) {
        return;
    }
    va_start(args, fmt);
    vsnprintf(buf->text[buf->count], OUT_LINE_CAP, fmt, args);
    va_end(args);
    buf->count += 1;
}
