#include "app.h"

static int compare_score(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a == b) {
        return 0;
    }
    return a < b ? -1 : 1;
}

int analytics_median(const int *scores, int count) {
    if (count <= 0) {
        return 0;
    }
    int ordered[MAX_EVENTS];
    int index = 0;
    while (index < count) {
        ordered[index] = scores[index];
        index += 1;
    }
    qsort(ordered, (size_t)count, sizeof(int), compare_score);
    int middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

void analytics_summarize(Store *store, Summary *summary) {
    Event events[MAX_EVENTS];
    int count = store_collect(store, events);
    summary->count = count;
    summary->total_duration = 0;
    summary->coverage = 0;
    summary->mean_score = 0;
    summary->median_score = 0;
    if (count == 0) {
        return;
    }
    int scores[MAX_EVENTS];
    int total_score = 0;
    int index = 0;
    while (index < count) {
        summary->total_duration += event_duration(&events[index]);
        total_score += events[index].score;
        scores[index] = events[index].score;
        index += 1;
    }
    summary->coverage = query_covering_span(events, count);
    summary->mean_score = total_score / count;
    summary->median_score = analytics_median(scores, count);
}
