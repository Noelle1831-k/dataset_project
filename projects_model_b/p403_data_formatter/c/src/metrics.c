#include "common.h"

static int metrics_compare_ints(const void *left, const void *right) {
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

int64_t met_floor_div(int64_t numerator, int64_t denominator) {
    if (numerator >= 0) {
        return numerator / denominator;
    }
    return -(((-numerator) + denominator - 1) / denominator);
}

int64_t met_median(int64_t *values, size_t count) {
    size_t middle;
    if (count == 0) {
        return 0;
    }
    qsort(values, count, sizeof(int64_t), metrics_compare_ints);
    middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return met_floor_div(values[middle - 1] + values[middle], 2);
}

void met_column(const int64_t *values, size_t count, int64_t *total, int64_t *low,
                int64_t *high, int64_t *middle) {
    size_t i;
    int64_t sum = 0;
    int64_t minimum = 0;
    int64_t maximum = 0;
    if (count > 0) {
        minimum = values[0];
        maximum = values[0];
    }
    for (i = 0; i < count; i++) {
        sum += values[i];
        if (values[i] < minimum) {
            minimum = values[i];
        }
        if (values[i] > maximum) {
            maximum = values[i];
        }
    }
    *total = sum;
    *low = minimum;
    *high = maximum;
    *middle = met_median((int64_t *)values, count);
}

StatusCode met_report(const Dataset *dataset) {
    size_t column;
    size_t row;
    printf("OK REPORT %s rows=%zu unique=%zu\n", dataset->id, dataset->nrows,
           srch_unique(dataset));
    for (column = 0; column < dataset->ncols; column++) {
        int64_t *values = NULL;
        int64_t total;
        int64_t low;
        int64_t high;
        int64_t middle;
        if (dataset->nrows > 0) {
            values = (int64_t *)malloc(dataset->nrows * sizeof(int64_t));
            if (values == NULL) {
                return ST_MEMORY;
            }
            for (row = 0; row < dataset->nrows; row++) {
                values[row] = dataset->cells[row * dataset->ncols + column];
            }
        }
        met_column(values, dataset->nrows, &total, &low, &high, &middle);
        printf("COL %s sum=%" PRId64 " min=%" PRId64 " max=%" PRId64 " median=%" PRId64 "\n",
               dataset->columns[column], total, low, high, middle);
        free(values);
    }
    return ST_OK;
}
