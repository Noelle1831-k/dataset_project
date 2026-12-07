#include "common.h"

static int compare_i64(const void *left, const void *right) {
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

void met_summarize(Racer *const racers[], int count, Metrics *metrics) {
    memset(metrics, 0, sizeof(Metrics));
    int64_t values[MAX_RACERS];
    for (int index = 0; index < count; index++) {
        const Racer *racer = racers[index];
        values[index] = racer->distance;
        if (strcmp(racer->status, "READY") == 0) {
            metrics->ready++;
        } else if (strcmp(racer->status, "ACTIVE") == 0) {
            metrics->active++;
        } else if (strcmp(racer->status, "LOW") == 0) {
            metrics->low++;
        } else if (strcmp(racer->status, "FINISHED") == 0) {
            metrics->finished++;
        }
    }
    metrics->count = count;
    if (count == 0) {
        return;
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    int64_t total = 0;
    for (int index = 0; index < count; index++) {
        total += values[index];
    }
    metrics->mean = total / count;
    metrics->median = values[(count - 1) / 2];
    metrics->minimum = values[0];
    metrics->maximum = values[count - 1];
}

void met_render(const Metrics *metrics, char *line, size_t capacity) {
    snprintf(line, capacity,
             "STATS count=%" PRId64 " mean=%" PRId64 " median=%" PRId64
             " min=%" PRId64 " max=%" PRId64 " ready=%" PRId64
             " active=%" PRId64 " low=%" PRId64 " finished=%" PRId64,
             metrics->count, metrics->mean, metrics->median, metrics->minimum,
             metrics->maximum, metrics->ready, metrics->active, metrics->low,
             metrics->finished);
}

void resp_add(Response *response, const char *format, ...) {
    if (response->count >= MAX_OUT_LINES) {
        return;
    }
    va_list arguments;
    va_start(arguments, format);
    vsnprintf(response->lines[response->count], OUT_LINE_LEN, format, arguments);
    va_end(arguments);
    response->count++;
}
