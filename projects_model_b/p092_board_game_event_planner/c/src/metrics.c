#include "common.h"

bool out_add(OutputLines *out, const char *line)
{
    if (out->count >= MAX_OUT_LINES || strlen(line) >= MAX_OUT_LINE) {
        return false;
    }
    snprintf(out->lines[out->count], sizeof(out->lines[out->count]),
             "%s", line);
    out->count += 1;
    return true;
}

static int compare_i64(const void *left_ptr, const void *right_ptr)
{
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    return left < right ? -1 : (left > right ? 1 : 0);
}

void met_evaluate(const Event *event, MetSummary *summary)
{
    int64_t total_minutes = 0;
    int64_t total_complexity = 0;
    for (int index = 0; index < event->plan_count; index += 1) {
        total_minutes += event->plans[index].minutes;
        total_complexity += event->plans[index].complexity;
    }
    int64_t count = (int64_t)event->plan_count;
    int64_t complexity_bp = 0;
    int64_t median_minutes = 0;
    if (count > 0) {
        int64_t lengths[MAX_PLANS];
        for (int index = 0; index < event->plan_count; index += 1) {
            lengths[index] = event->plans[index].minutes;
        }
        qsort(lengths, (size_t)count, sizeof(int64_t), compare_i64);
        complexity_bp = (total_complexity * 10000) / count;
        median_minutes = lengths[count / 2];
    }
    summary->attendees = (int64_t)event->attendee_count;
    summary->capacity = event->capacity;
    summary->plans = count;
    summary->total_minutes = total_minutes;
    summary->complexity_bp = complexity_bp;
    summary->median_minutes = median_minutes;
}

StatusCode met_render_summary(const Event *event, const MetSummary *summary,
                              OutputLines *out)
{
    char line[MAX_OUT_LINE];
    snprintf(line, sizeof(line),
             "REPORT %s attendees=%" PRId64 " capacity=%" PRId64
             " plans=%" PRId64 " total_minutes=%" PRId64
             " complexity_bp=%" PRId64 " median_minutes=%" PRId64,
             event->event_id, summary->attendees, summary->capacity,
             summary->plans, summary->total_minutes, summary->complexity_bp,
             summary->median_minutes);
    return out_add(out, line) ? ST_OK : ST_LIMIT;
}
