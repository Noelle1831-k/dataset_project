#include "app.h"

long long checksum_of(const Store *store) {
    long long total = 0;
    int index = 0;
    while (index < store->count) {
        const Frame *frame = &store->frames[index];
        total += (long long)frame->x * 3;
        total += (long long)frame->y * 5;
        total += (long long)frame->w * 7;
        total += (long long)frame->h * 11;
        total += (long long)frame->lum * 13;
        index++;
    }
    long long remainder = total % MODULUS;
    if (remainder < 0) {
        remainder += MODULUS;
    }
    return remainder;
}

static int compare_lums(const void *left_ptr, const void *right_ptr) {
    int left = *(const int *)left_ptr;
    int right = *(const int *)right_ptr;
    if (left < right) {
        return -1;
    }
    return left > right ? 1 : 0;
}

Stats compute_stats(const Store *store) {
    Stats stats = {0, 0, 0, 0, 0, 0, 0, 0};
    int count = store->count;
    if (count == 0) {
        return stats;
    }
    long long total_area = 0;
    long long total_lum = 0;
    int lums[CAPACITY];
    int index = 0;
    while (index < count) {
        const Frame *frame = &store->frames[index];
        total_area += area_of(frame);
        total_lum += frame->lum;
        lums[index] = frame->lum;
        index++;
    }
    qsort(lums, (size_t)count, sizeof(int), compare_lums);
    stats.count = count;
    stats.area = total_area;
    stats.mean = (int)(total_lum / count);
    if (count % 2 == 1) {
        stats.median = lums[count / 2];
    } else {
        stats.median = (lums[count / 2 - 1] + lums[count / 2]) / 2;
    }
    stats.minimum = lums[0];
    stats.maximum = lums[count - 1];
    stats.span = store_span_width(store);
    stats.checksum = checksum_of(store);
    return stats;
}

void ids_line(char *out, const char *prefix, const IdList *ids) {
    if (ids->count == 0) {
        sprintf(out, "%s 0", prefix);
        return;
    }
    int written = sprintf(out, "%s %d", prefix, ids->count);
    int index = 0;
    while (index < ids->count) {
        written += sprintf(out + written, " %s", ids->ids[index]);
        index++;
    }
}

void stats_line(char *out, const Stats *stats) {
    sprintf(out, "OK STATS %d %lld %d %d %d %d %d %lld",
            stats->count, stats->area, stats->mean, stats->median,
            stats->minimum, stats->maximum, stats->span, stats->checksum);
}
