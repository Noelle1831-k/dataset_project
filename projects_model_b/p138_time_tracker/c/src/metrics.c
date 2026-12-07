#include "common.h"

static int met_compare_i64(const void *first, const void *second) {
    int64_t left = *(const int64_t *)first;
    int64_t right = *(const int64_t *)second;
    if (left < right) {
        return -1;
    }
    return left > right ? 1 : 0;
}

int64_t met_util_bp(int64_t actual, int64_t budget) {
    if (budget <= 0) {
        return 0;
    }
    return (actual * 10000) / budget;
}

static int64_t met_median(int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), met_compare_i64);
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static int64_t met_p90(int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), met_compare_i64);
    int index = (9 * (count - 1)) / 10;
    return values[index];
}

const char *met_error_tag(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "SYNTAX";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_STATE: return "STATE";
        case ST_RANGE: return "RANGE";
        case ST_UNKNOWN: return "UNKNOWN";
        case ST_OK: break;
    }
    return "INTERNAL";
}

void met_report_line(const Task *task, char *out, size_t cap) {
    snprintf(out, cap,
             "REPORT %s %s %s %" PRId64 " %" PRId64 " %" PRId64
             " %d %" PRId64 " %s %d",
             task->id, task->name, task->category, task->budget,
             task->actual, met_util_bp(task->actual, task->budget),
             task->sessions, task->alert_at, dom_status(task),
             dom_is_alert(task) ? 1 : 0);
}

void met_summary_line(const Registry *reg, char *out, size_t cap) {
    int64_t total_actual = 0;
    int64_t total_budget = 0;
    int alerts = 0;
    int64_t values[MAX_TASKS];
    for (int i = 0; i < reg->count; ++i) {
        const Task *task = &reg->items[i];
        total_actual += task->actual;
        total_budget += task->budget;
        values[i] = task->actual;
        if (dom_is_alert(task)) {
            ++alerts;
        }
    }
    int64_t average = reg->count == 0 ? 0 : total_actual / reg->count;
    snprintf(out, cap,
             "SUMMARY %d %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64
             " %" PRId64 " %d",
             reg->count, total_actual, total_budget, average,
             met_median(values, reg->count),
             met_p90(values, reg->count), alerts);
}

void met_rank_line(int position, const Task *task, char *out, size_t cap) {
    snprintf(out, cap,
             "RANK %d %s %" PRId64 " %" PRId64 " %d %d",
             position, task->id, task->actual,
             met_util_bp(task->actual, task->budget), task->sessions,
             dom_is_alert(task) ? 1 : 0);
}

void met_header_line(const char *selector, int shown, char *out, size_t cap) {
    snprintf(out, cap, "LEADERBOARD %s %d", selector, shown);
}
