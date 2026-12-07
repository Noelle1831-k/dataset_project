#include "common.h"

static int compare_days(const void *left, const void *right) {
    int64_t first = *(const int64_t *)left;
    int64_t second = *(const int64_t *)right;
    return (first > second) - (first < second);
}

void met_summarize(const Episode *episodes, size_t count, Summary *out) {
    out->total = (int64_t)count;
    out->open = 0;
    out->rehab = 0;
    out->cleared = 0;
    out->avg_severity = 0;
    out->median_days = 0;
    if (count == 0) {
        return;
    }
    int64_t severity_total = 0;
    int64_t *days = (int64_t *)malloc(count * sizeof(int64_t));
    if (days == NULL) {
        return;
    }
    for (size_t index = 0; index < count; ++index) {
        severity_total += episodes[index].severity;
        days[index] = episodes[index].days;
        const char *status = dom_status_for(episodes[index].progress);
        if (strcmp(status, "open") == 0) {
            out->open += 1;
        } else if (strcmp(status, "rehab") == 0) {
            out->rehab += 1;
        } else {
            out->cleared += 1;
        }
    }
    out->avg_severity = severity_total / (int64_t)count;
    qsort(days, count, sizeof(int64_t), compare_days);
    size_t middle = count / 2;
    if (count % 2 == 1) {
        out->median_days = days[middle];
    } else {
        out->median_days = (days[middle - 1] + days[middle]) / 2;
    }
    free(days);
}

void met_format_episode(const Episode *episode, char *buffer, size_t capacity) {
    snprintf(buffer, capacity,
             "EP %s athlete=%s injury=%s severity=%" PRId64 " days=%" PRId64
             " status=%s progress=%" PRId64,
             episode->episode_id, episode->athlete_id, episode->injury,
             episode->severity, episode->days,
             dom_status_for(episode->progress), episode->progress);
}

void met_format_rank(int64_t rank, const char *athlete_id, int64_t score,
                     const Summary *summary, char *buffer, size_t capacity) {
    snprintf(buffer, capacity,
             "RANK %" PRId64 " %s score=%" PRId64 " open=%" PRId64
             " rehab=%" PRId64 " cleared=%" PRId64,
             rank, athlete_id, score, summary->open, summary->rehab,
             summary->cleared);
}
