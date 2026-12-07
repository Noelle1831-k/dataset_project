#include "common.h"

static int metrics_i64_compare(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

int64_t met_floor_div(int64_t numerator, int64_t denominator) {
    if (numerator >= 0) {
        return numerator / denominator;
    }
    return -((-numerator + denominator - 1) / denominator);
}

static int64_t metrics_median(const int64_t *sorted, int count) {
    const int middle = count / 2;
    if (count % 2 == 1) {
        return sorted[middle];
    }
    return met_floor_div(sorted[middle - 1] + sorted[middle], 2);
}

void met_report(const DomDataset *dataset) {
    printf("REPORT %s rows=%d cols=%d\n", dataset->id, dataset->nrows, dataset->ncols);
    if (dataset->nrows == 0) {
        return;
    }
    int64_t *values = (int64_t *)malloc((size_t)dataset->nrows * sizeof(int64_t));
    int64_t *deviations = (int64_t *)malloc((size_t)dataset->nrows * sizeof(int64_t));
    if (values == NULL || deviations == NULL) {
        free(values);
        free(deviations);
        printf("ERR INTERNAL\n");
        return;
    }
    for (int col = 0; col < dataset->ncols; col += 1) {
        for (int row = 0; row < dataset->nrows; row += 1) {
            values[row] = dataset->rows[row].vals[col];
        }
        qsort(values, (size_t)dataset->nrows, sizeof(int64_t), metrics_i64_compare);
        int64_t total = 0;
        for (int row = 0; row < dataset->nrows; row += 1) {
            total += values[row];
        }
        const int64_t median = metrics_median(values, dataset->nrows);
        const int64_t mean_milli = met_floor_div(total * 1000, dataset->nrows);
        int64_t median_milli = median * 1000;
        if (dataset->nrows % 2 == 0) {
            const int middle = dataset->nrows / 2;
            median_milli = met_floor_div(
                (values[middle - 1] + values[middle]) * 1000, 2);
        }
        for (int row = 0; row < dataset->nrows; row += 1) {
            deviations[row] = llabs(values[row] - median);
        }
        qsort(deviations, (size_t)dataset->nrows, sizeof(int64_t), metrics_i64_compare);
        const int64_t mad = metrics_median(deviations, dataset->nrows);
        int outliers = 0;
        for (int row = 0; row < dataset->nrows; row += 1) {
            if (llabs(values[row] - median) > 2 * mad) {
                outliers += 1;
            }
        }
        printf("COL %d min=%" PRId64 " max=%" PRId64 " mean_milli=%" PRId64
               " median_milli=%" PRId64 " mad=%" PRId64 " outliers=%d\n",
               col + 1, values[0], values[dataset->nrows - 1], mean_milli,
               median_milli, mad, outliers);
    }
    free(values);
    free(deviations);
}
