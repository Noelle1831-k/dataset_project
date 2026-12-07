#include "common.h"

static int compare_i64(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

int64_t met_mean(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        total += values[i];
    }
    return total / (int64_t)count;
}

int64_t met_median(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t data[NA_MAX_NOTES];
    memcpy(data, values, sizeof(int64_t) * (size_t)count);
    qsort(data, (size_t)count, sizeof(int64_t), compare_i64);
    if (count % 2 == 1) {
        return data[count / 2];
    }
    return (data[count / 2 - 1] + data[count / 2]) / 2;
}

int64_t met_percentile(const int64_t *values, int count, int pct) {
    if (count <= 0) {
        return 0;
    }
    int64_t data[NA_MAX_NOTES];
    memcpy(data, values, sizeof(int64_t) * (size_t)count);
    qsort(data, (size_t)count, sizeof(int64_t), compare_i64);
    const int index = (count - 1) * pct / 100;
    return data[index];
}

void met_summarize(const Note *notes, int count, int64_t *mean,
                   int64_t *median, int64_t *p90) {
    int64_t words[NA_MAX_NOTES];
    for (int i = 0; i < count && i < NA_MAX_NOTES; ++i) {
        words[i] = notes[i].words;
    }
    *mean = met_mean(words, count);
    *median = met_median(words, count);
    *p90 = met_percentile(words, count, 90);
}

void met_header(char *out, size_t cap, const char *label, const char *const keys[],
                const int64_t *values, int count) {
    size_t used = (size_t)snprintf(out, cap, "%s", label);
    for (int i = 0; i < count; ++i) {
        if (used >= cap) {
            break;
        }
        const int written = snprintf(out + used, cap - used, " %s=%" PRId64,
                                     keys[i], values[i]);
        if (written < 0) {
            break;
        }
        used += (size_t)written;
    }
}
