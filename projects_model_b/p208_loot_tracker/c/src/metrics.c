#include "common.h"

int64_t met_percentile(const int64_t *values, int count, int64_t step) {
    if (count == 0) return 0;
    int64_t index = ((int64_t)count - 1) * step / 100;
    return values[index];
}

int64_t met_median(const int64_t *values, int count) {
    if (count == 0) return 0;
    int middle = count / 2;
    if (count % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

static int compare_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    return a > b ? 1 : 0;
}

StatusCode met_summarize(const Item *items, int count, int64_t clock, Summary *out) {
    if (count <= 0) return ST_EMPTY;
    int64_t values[DOM_CAPACITY];
    for (int index = 0; index < count; ++index) values[index] = items[index].value;
    qsort(values, (size_t)count, sizeof(int64_t), compare_values);
    int64_t total_qty = 0;
    int64_t total_value = 0;
    int64_t expired = 0;
    for (int index = 0; index < count; ++index) {
        total_qty += items[index].qty;
        total_value += items[index].value;
        if (strcmp(dom_status(&items[index], clock), DOM_STATUSES[1]) == 0) {
            expired += 1;
        }
    }
    out->count = count;
    out->qty = total_qty;
    out->value = total_value;
    out->mean = total_value / count;
    out->median = met_median(values, count);
    out->p90 = met_percentile(values, count, 90);
    out->expired = expired;
    out->active = (int64_t)count - expired;
    return ST_OK;
}

StatusCode met_format(const Summary *summary, char *out, size_t cap) {
    int written = snprintf(out, cap,
                           "OK REPORT count=%" PRId64 " qty=%" PRId64
                           " value=%" PRId64 " mean=%" PRId64 " median=%" PRId64
                           " p90=%" PRId64 " expired=%" PRId64 " active=%" PRId64,
                           summary->count, summary->qty, summary->value,
                           summary->mean, summary->median, summary->p90,
                           summary->expired, summary->active);
    if (written < 0 || (size_t)written >= cap) return ST_INTERNAL;
    return ST_OK;
}
