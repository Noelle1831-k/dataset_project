#include "common.h"

static int met_compare(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

int64_t met_mean(const int64_t *values, size_t count) {
    if (count == 0) return 0;
    int64_t total = 0;
    for (size_t index = 0; index < count; ++index) total += values[index];
    return total / (int64_t)count;
}

int64_t met_lower_median(const int64_t *values, size_t count) {
    if (count == 0) return 0;
    int64_t *copy = (int64_t *)malloc(count * sizeof(int64_t));
    if (copy == NULL) return 0;
    memcpy(copy, values, count * sizeof(int64_t));
    qsort(copy, count, sizeof(int64_t), met_compare);
    int64_t result = copy[(count - 1) / 2];
    free(copy);
    return result;
}

int64_t met_percentile(const int64_t *values, size_t count, int percent) {
    if (count == 0) return 0;
    int64_t *copy = (int64_t *)malloc(count * sizeof(int64_t));
    if (copy == NULL) return 0;
    memcpy(copy, values, count * sizeof(int64_t));
    qsort(copy, count, sizeof(int64_t), met_compare);
    int64_t rank = ((int64_t)percent * (int64_t)count + 99) / 100;
    if (rank < 1) rank = 1;
    if (rank > (int64_t)count) rank = (int64_t)count;
    int64_t result = copy[(size_t)rank - 1];
    free(copy);
    return result;
}

Stats met_evaluate(const Frame *frames, size_t count) {
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    stats.count = (int64_t)count;
    if (count == 0) return stats;
    int64_t *ratings = (int64_t *)malloc(count * sizeof(int64_t));
    if (ratings == NULL) return stats;
    int64_t rating_total = 0;
    int64_t area_total = 0;
    for (size_t index = 0; index < count; ++index) {
        ratings[index] = frames[index].rating;
        rating_total += frames[index].rating;
        area_total += dom_area(&frames[index]);
        int64_t area = dom_area(&frames[index]);
        if (index == 0 || area < stats.min_area) stats.min_area = area;
        if (index == 0 || area > stats.max_area) stats.max_area = area;
    }
    stats.mean_rating = rating_total / (int64_t)count;
    stats.median_rating = met_lower_median(ratings, count);
    stats.p90_rating = met_percentile(ratings, count, 90);
    stats.mean_area = area_total / (int64_t)count;
    free(ratings);
    return stats;
}

bool met_format_stats(const Frame *frames, size_t count, char *out, size_t capacity) {
    Stats stats = met_evaluate(frames, count);
    int written = snprintf(out, capacity,
        "STATS count=%" PRId64 " mean_rating=%" PRId64 " median_rating=%" PRId64
        " p90_rating=%" PRId64 " min_area=%" PRId64 " max_area=%" PRId64
        " mean_area=%" PRId64,
        stats.count, stats.mean_rating, stats.median_rating, stats.p90_rating,
        stats.min_area, stats.max_area, stats.mean_area);
    return written >= 0 && (size_t)written < capacity;
}

bool met_add_line(LineBuffer *buffer, const char *line) {
    if (buffer->count >= MAX_OUT_LINES) return false;
    snprintf(buffer->lines[buffer->count], FRAME_LINE_MAX, "%s", line);
    buffer->count += 1;
    return true;
}

void met_clear(LineBuffer *buffer) {
    buffer->count = 0;
}
