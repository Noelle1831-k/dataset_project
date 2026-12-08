#include "common.h"

#include <stdarg.h>

void out_init(OutBuf *out, char *data, size_t cap)
{
    out->data = data;
    out->len = 0;
    out->cap = cap;
}

void out_line(OutBuf *out, const char *fmt, ...)
{
    va_list args;
    size_t room;
    size_t written;
    if (out->len >= out->cap) {
        return;
    }
    room = out->cap - out->len;
    va_start(args, fmt);
    vsnprintf(out->data + out->len, room, fmt, args);
    va_end(args);
    written = strlen(out->data + out->len);
    if (written + 1 >= room) {
        out->len = out->cap;
        return;
    }
    out->data[out->len + written] = '\n';
    out->len += written + 1;
    out->data[out->len] = '\0';
}

int64_t met_mean(const int64_t *values, int count)
{
    int64_t total = 0;
    if (count <= 0) {
        return 0;
    }
    for (int index = 0; index < count; index += 1) {
        total += values[index];
    }
    return total / count;
}

static int by_value(const void *left, const void *right)
{
    int64_t first = *(const int64_t *)left;
    int64_t second = *(const int64_t *)right;
    if (first < second) {
        return -1;
    }
    return first > second ? 1 : 0;
}

int64_t met_median(const int64_t *values, int count)
{
    int64_t ordered[MAX_TIMERS];
    int middle;
    if (count <= 0) {
        return 0;
    }
    for (int index = 0; index < count; index += 1) {
        ordered[index] = values[index];
    }
    qsort(ordered, (size_t)count, sizeof(int64_t), by_value);
    middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

int64_t met_percentile(const int64_t *values, int count, int64_t num,
                       int64_t den)
{
    int64_t ordered[MAX_TIMERS];
    int64_t span;
    int64_t index;
    if (count <= 0) {
        return 0;
    }
    for (int slot = 0; slot < count; slot += 1) {
        ordered[slot] = values[slot];
    }
    qsort(ordered, (size_t)count, sizeof(int64_t), by_value);
    span = (int64_t)count - 1;
    index = (span * num) / den;
    return ordered[index];
}

void met_filter(const Timer *rows, int count, OutBuf *out)
{
    out_line(out, "FILTER count=%d", count);
    for (int index = 0; index < count; index += 1) {
        const Timer *timer = &rows[index];
        out_line(out, "ROW id=%s phase=%s state=%s turns=%" PRId64
                 " remaining=%" PRId64 " alert=%s",
                 timer->ident, timer->phase, dom_state_name(timer->state),
                 timer->turns, dom_remaining(timer),
                 timer->flagged ? "yes" : "no");
    }
}

void met_rank(const Timer *rows, int count, OutBuf *out)
{
    out_line(out, "RANK count=%d", count);
    for (int index = 0; index < count; index += 1) {
        const Timer *timer = &rows[index];
        out_line(out, "RANK pos=%d id=%s remaining=%" PRId64 " phase=%s",
                 index + 1, timer->ident, dom_remaining(timer), timer->phase);
    }
}

void met_stats(const Timer *items, int count, int64_t ticks, int64_t rollbacks,
               OutBuf *out)
{
    int64_t values[MAX_TIMERS];
    int64_t active = 0;
    int64_t paused = 0;
    int64_t finished = 0;
    int64_t alerts = 0;
    int64_t total_turns = 0;
    for (int index = 0; index < count; index += 1) {
        const Timer *timer = &items[index];
        values[index] = timer->used;
        alerts += timer->alerts;
        total_turns += timer->total_turns;
        if (timer->state == TS_ACTIVE) {
            active += 1;
        } else if (timer->state == TS_PAUSED) {
            paused += 1;
        } else if (timer->state == TS_FINISHED) {
            finished += 1;
        }
    }
    out_line(out, "STATS count=%d active=%" PRId64 " paused=%" PRId64
             " finished=%" PRId64 " alerts=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " p90=%" PRId64 " total_turns=%" PRId64
             " ticks=%" PRId64 " rollbacks=%" PRId64,
             count, active, paused, finished, alerts, met_mean(values, count),
             met_median(values, count), met_percentile(values, count, 9, 10),
             total_turns, ticks, rollbacks);
}
