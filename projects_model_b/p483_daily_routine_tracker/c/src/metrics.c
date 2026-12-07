#include "common.h"

static int compare_int64(const void *left, const void *right) {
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

Metrics met_evaluate(const Routine *routine) {
    Metrics result;
    int64_t values[SLOTS];
    int logged_values = 0;
    int64_t total = 0;
    memset(&result, 0, sizeof(result));
    snprintf(result.id, sizeof(result.id), "%s", routine->id);
    snprintf(result.name, sizeof(result.name), "%s", routine->name);
    snprintf(result.status, sizeof(result.status), "%s", "NO_DATA");
    dom_days_label(routine->days_mask, result.days);
    result.target = routine->target;
    result.priority = routine->priority;
    for (int slot = 0; slot < SLOTS; ++slot) {
        int64_t value = routine->logs[slot];
        if (value >= 0) {
            values[logged_values++] = value;
            total += value;
        }
    }
    result.logged = logged_values;
    result.total = total;
    result.mean = logged_values == 0 ? 0 : total / logged_values;
    qsort(values, (size_t)logged_values, sizeof(int64_t), compare_int64);
    result.median = logged_values == 0 ? 0 : values[(logged_values - 1) / 2];
    result.scheduled = dom_scheduled_count(routine->days_mask);
    int64_t met = 0;
    int64_t streak = 0;
    int64_t current = 0;
    for (int slot = 0; slot < SLOTS; ++slot) {
        if (!dom_is_scheduled(routine->days_mask, slot)) {
            continue;
        }
        int64_t value = routine->logs[slot];
        if (value >= 0 && value >= routine->target) {
            met += 1;
            current += 1;
            if (current > streak) {
                streak = current;
            }
        } else {
            current = 0;
        }
    }
    result.met = met;
    result.adherence = result.scheduled == 0 ? 0 : met * 10000 / result.scheduled;
    result.streak = streak;
    snprintf(result.status, sizeof(result.status), "%s",
             dom_status_for(result.logged, result.adherence));
    result.score = result.adherence + routine->priority * 100 + streak * 50;
    return result;
}

int64_t met_value(const Metrics *metrics, const char *metric) {
    if (strcmp(metric, "minutes") == 0) {
        return metrics->total;
    }
    if (strcmp(metric, "adherence") == 0) {
        return metrics->adherence;
    }
    if (strcmp(metric, "streak") == 0) {
        return metrics->streak;
    }
    return metrics->score;
}

void met_format_report(const Metrics *metrics, char *out, size_t cap) {
    snprintf(out, cap,
             "REPORT id=%s name=%s target=%" PRId64 " priority=%" PRId64
             " days=%s logged=%" PRId64 " total=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " met=%" PRId64 " scheduled=%" PRId64
             " adherence=%" PRId64 " streak=%" PRId64 " status=%s score=%" PRId64,
             metrics->id, metrics->name, metrics->target, metrics->priority,
             metrics->days, metrics->logged, metrics->total, metrics->mean,
             metrics->median, metrics->met, metrics->scheduled,
             metrics->adherence, metrics->streak, metrics->status,
             metrics->score);
}

void met_format_header(const char *metric, int count, char *out, size_t cap) {
    snprintf(out, cap, "LEADERBOARD metric=%s count=%d", metric, count);
}

void met_format_rank(int rank, const Metrics *metrics, const char *metric,
                     char *out, size_t cap) {
    snprintf(out, cap,
             "RANK rank=%d id=%s metric=%s value=%" PRId64 " adherence=%" PRId64
             " streak=%" PRId64 " total=%" PRId64 " priority=%" PRId64,
             rank, metrics->id, metric, met_value(metrics, metric),
             metrics->adherence, metrics->streak, metrics->total,
             metrics->priority);
}
