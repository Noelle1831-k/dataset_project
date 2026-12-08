#include "common.h"

static int compare_ints(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;

    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int median_of(int *values, int count)
{
    int middle;

    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int), compare_ints);
    middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static int p90_of(int *values, int count)
{
    int index;

    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int), compare_ints);
    index = (90 * count - 1) / 100;
    return values[index];
}

int met_report(MetricsCalculator *metrics, char lines[][PP_LINE_CAP],
               int max_lines)
{
    Registry *registry = metrics->registry;
    int *opacities = NULL;
    int *sizes = NULL;
    int total = registry->count;
    int opacity_total = 0;
    int size_total = 0;
    int min_size = 0;
    int max_size = 0;
    int brush_totals[PP_BRUSH_COUNT];
    int low = 0;
    int high = 0;
    int oversize = 0;
    int index;
    int count = 0;
    char brush_line[PP_LINE_CAP];
    int written;

    opacities = (int *)malloc((size_t)(total > 0 ? total : 1) * sizeof(int));
    sizes = (int *)malloc((size_t)(total > 0 ? total : 1) * sizeof(int));
    if (opacities == NULL || sizes == NULL) {
        free(opacities);
        free(sizes);
        return 0;
    }
    for (index = 0; index < total; index++) {
        opacities[index] = registry->rows[index].opacity;
        sizes[index] = registry->rows[index].size;
        opacity_total += opacities[index];
        size_total += sizes[index];
    }
    if (total > 0) {
        min_size = sizes[0];
        max_size = sizes[0];
        for (index = 1; index < total; index++) {
            if (sizes[index] < min_size) {
                min_size = sizes[index];
            }
            if (sizes[index] > max_size) {
                max_size = sizes[index];
            }
        }
    }
    ops_alert_counts(metrics->engine, &low, &high, &oversize);
    reg_count_by_brush(registry, brush_totals);
    if (count < max_lines) {
        snprintf(lines[count], PP_LINE_CAP, "REPORT total=%d", total);
        count++;
    }
    if (count < max_lines) {
        snprintf(lines[count], PP_LINE_CAP,
                 "OPACITY mean=%d median=%d p90=%d",
                 total > 0 ? opacity_total / total : 0,
                 median_of(opacities, total), p90_of(opacities, total));
        count++;
    }
    if (count < max_lines) {
        snprintf(lines[count], PP_LINE_CAP, "OPACITY low=%d high=%d", low, high);
        count++;
    }
    if (count < max_lines) {
        snprintf(lines[count], PP_LINE_CAP, "SIZE total=%d min=%d max=%d",
                 size_total, min_size, max_size);
        count++;
    }
    if (count < max_lines) {
        snprintf(lines[count], PP_LINE_CAP, "ALERT oversize=%d", oversize);
        count++;
    }
    written = snprintf(brush_line, sizeof(brush_line), "BRUSH");
    for (index = 0; index < PP_BRUSH_COUNT; index++) {
        written += snprintf(brush_line + written,
                            sizeof(brush_line) - (size_t)written,
                            " %s=%d", PP_BRUSHES[index], brush_totals[index]);
    }
    if (count < max_lines) {
        snprintf(lines[count], PP_LINE_CAP, "%s", brush_line);
        count++;
    }
    free(opacities);
    free(sizes);
    return count;
}
