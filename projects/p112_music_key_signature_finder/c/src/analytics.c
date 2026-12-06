#include "app.h"

static int compare_ints(const void *left_ptr, const void *right_ptr) {
    int left = *(const int *)left_ptr;
    int right = *(const int *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

KeyStats statistics(const Store *store) {
    KeyStats stats;
    Session **sessions;
    int *confidences = NULL;
    int count = 0;
    int index;
    int total_confidence = 0;
    stats.count = 0;
    stats.notes = 0;
    stats.distinct = 0;
    stats.average = 0;
    stats.median = 0;
    stats.minimum = 0;
    stats.maximum = 0;
    stats.major = 0;
    stats.minor = 0;
    sessions = collect_sessions(store, &count);
    if (count == 0) {
        free(sessions);
        return stats;
    }
    confidences = (int *)malloc((size_t)count * sizeof(int));
    if (confidences == NULL) {
        free(sessions);
        return stats;
    }
    for (index = 0; index < count; index += 1) {
        KeyResult result;
        stats.notes += sessions[index]->length;
        stats.distinct += distinct_count(sessions[index]->notes,
                                         sessions[index]->length);
        result = analyze_notes(sessions[index]->notes, sessions[index]->length);
        confidences[index] = result.confidence;
        if (strcmp(result.mode, "major") == 0) {
            stats.major += 1;
        } else {
            stats.minor += 1;
        }
    }
    stats.count = count;
    qsort(confidences, (size_t)count, sizeof(int), compare_ints);
    for (index = 0; index < count; index += 1) {
        total_confidence += confidences[index];
    }
    stats.average = total_confidence / count;
    if (count % 2 == 1) {
        stats.median = confidences[count / 2];
    } else {
        stats.median = (confidences[count / 2 - 1] +
                        confidences[count / 2]) / 2;
    }
    stats.minimum = confidences[0];
    stats.maximum = confidences[count - 1];
    free(confidences);
    free(sessions);
    return stats;
}

void format_stats(const KeyStats *stats, char *output, size_t capacity) {
    snprintf(output, capacity, "STATS %d %d %d %d %d %d %d %d",
             stats->count, stats->notes, stats->average, stats->median,
             stats->minimum, stats->maximum, stats->major, stats->minor);
}
