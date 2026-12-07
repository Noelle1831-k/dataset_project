#include "common.h"

static int compare_ints(const void *left, const void *right) {
    const int a_value = *(const int *)left;
    const int b_value = *(const int *)right;
    if (a_value < b_value) {
        return -1;
    }
    if (a_value > b_value) {
        return 1;
    }
    return 0;
}

static int percentile_index(int count, int numerator, int denominator) {
    int index = (numerator * count + denominator - 1) / denominator - 1;
    if (index < 0) {
        index = 0;
    }
    if (index > count - 1) {
        index = count - 1;
    }
    return index;
}

static int median_width(const int *widths, int count) {
    if (count == 0) {
        return 0;
    }
    const int middle = count / 2;
    if (count % 2 == 1) {
        return widths[middle];
    }
    return (widths[middle - 1] + widths[middle]) / 2;
}

StatusCode met_report(const Registry *reg, LineSink sink, void *ctx) {
    int element_count = 0;
    int edge_count = 0;
    int64_t area = 0;
    reg_totals(reg, &element_count, &edge_count, &area);
    int *widths = NULL;
    if (element_count > 0) {
        widths = (int *)malloc((size_t)element_count * sizeof(int));
        if (widths == NULL) {
            return ST_INTERNAL;
        }
    }
    for (int index = 0; index < element_count; ++index) {
        widths[index] = reg->items[index].w;
    }
    if (element_count > 1) {
        qsort(widths, (size_t)element_count, sizeof(int), compare_ints);
    }
    int64_t total_width = 0;
    for (int index = 0; index < element_count; ++index) {
        total_width += widths[index];
    }
    const int64_t mean_width = element_count == 0 ? 0 : total_width / element_count;
    int outliers = 0;
    for (int index = 0; index < element_count; ++index) {
        if ((int64_t)widths[index] > mean_width) {
            outliers += 1;
        }
    }
    const int p90 = element_count == 0 ? 0
        : widths[percentile_index(element_count, 9, 10)];
    const int64_t density = area * 10000 / ((int64_t)CANVAS_W * CANVAS_H);
    char line[512];
    snprintf(line, sizeof(line),
             "OK REPORT elements=%d edges=%d rev=%" PRId64 " area=%" PRId64
             " meanw=%" PRId64 " medianw=%d p90w=%d outliers=%d density_bp=%" PRId64,
             element_count, edge_count, reg->rev, area, mean_width,
             median_width(widths, element_count), p90, outliers, density);
    sink(line, ctx);
    for (int kind_index = 0; kind_index < 5; ++kind_index) {
        int count = 0;
        int64_t kind_area = 0;
        for (int index = 0; index < element_count; ++index) {
            if (strcmp(reg->items[index].kind, KINDS[kind_index]) == 0) {
                count += 1;
                kind_area += (int64_t)dom_area(&reg->items[index]);
            }
        }
        if (count > 0) {
            snprintf(line, sizeof(line), "KIND kind=%s count=%d area=%" PRId64,
                     KINDS[kind_index], count, kind_area);
            sink(line, ctx);
        }
    }
    free(widths);
    return ST_OK;
}
