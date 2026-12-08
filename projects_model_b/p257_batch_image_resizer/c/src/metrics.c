#include "common.h"

static int met_compare(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : a > b ? 1 : 0;
}

Metrics met_calculate(const ImageRecord *records, size_t count, int64_t resized) {
    Metrics data;
    memset(&data, 0, sizeof(data));
    data.resized = resized;
    data.count = (int64_t)count;
    if (count == 0) {
        return data;
    }
    int64_t *sizes = (int64_t *)malloc(count * sizeof(int64_t));
    if (sizes == NULL) {
        return data;
    }
    for (size_t i = 0; i < count; i++) {
        sizes[i] = dom_area(&records[i]);
    }
    qsort(sizes, count, sizeof(int64_t), met_compare);
    for (size_t i = 0; i < count; i++) {
        data.total += sizes[i];
    }
    data.mean = data.total / data.count;
    int64_t middle = data.count / 2;
    if (data.count % 2 == 1) {
        data.median = sizes[middle];
    } else {
        data.median = (sizes[middle - 1] + sizes[middle]) / 2;
    }
    int64_t rank = (9 * data.count + 9) / 10;
    data.p90 = sizes[rank - 1];
    for (size_t i = 0; i < count; i++) {
        if (sizes[i] > data.mean * 2) {
            data.outliers++;
        }
    }
    free(sizes);
    return data;
}

int met_render(const ImageRecord *records, size_t count, int64_t resized,
               char *out, size_t out_size) {
    Metrics data = met_calculate(records, count, resized);
    snprintf(out, out_size,
             "OK REPORT count=%" PRId64 " resized=%" PRId64
             " total=%" PRId64 " mean=%" PRId64 " median=%" PRId64
             " p90=%" PRId64 " outliers=%" PRId64,
             data.count, data.resized, data.total, data.mean,
             data.median, data.p90, data.outliers);
    return 1;
}
