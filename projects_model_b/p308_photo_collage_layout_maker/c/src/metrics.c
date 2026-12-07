#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

StatusCode met_render_report(const Registry *registry, const Template *layout,
                             char *output, size_t cap) {
    size_t count = 0;
    uint64_t index = 0;
    int64_t *values = NULL;
    int64_t total = 0;
    int64_t coverage = 0;
    int64_t mean = 0;
    int64_t median = 0;
    int64_t p90 = 0;
    int64_t outliers = 0;
    int64_t border_sum = 0;
    int64_t canvas = dom_canvas_area(layout);
    for (index = 0; index < registry->photo_count; ++index) {
        if (strcmp(registry->photos[index].template_id, layout->id) == 0) {
            count += 1;
        }
    }
    values = (int64_t *)malloc((count > 0 ? count : 1) * sizeof(int64_t));
    if (values == NULL) {
        return ST_RANGE;
    }
    count = 0;
    for (index = 0; index < registry->photo_count; ++index) {
        const Photo *photo = &registry->photos[index];
        if (strcmp(photo->template_id, layout->id) == 0) {
            values[count] = dom_photo_area(photo);
            border_sum += photo->border;
            count += 1;
        }
    }
    qsort(values, count, sizeof(int64_t), compare_i64);
    for (index = 0; index < count; ++index) {
        total += values[index];
    }
    coverage = total * 10000 / canvas;
    if (count > 0) {
        int64_t count64 = (int64_t)count;
        mean = total / count64;
        if (count % 2 == 1) {
            median = values[count / 2];
        } else {
            median = (values[count / 2 - 1] + values[count / 2]) / 2;
        }
        p90 = values[(9 * count64 + 9) / 10 - 1];
        for (index = 0; index < count; ++index) {
            if (values[index] * count64 > 2 * total) {
                outliers += 1;
            }
        }
    }
    snprintf(output, cap,
             "SUMMARY template=%s count=%" PRId64 " area=%" PRId64
             " coverage_bp=%" PRId64 " mean_area=%" PRId64
             " median_area=%" PRId64 " p90_area=%" PRId64
             " outliers=%" PRId64 " border_sum=%" PRId64,
             layout->id, (int64_t)count, total, coverage, mean, median, p90,
             outliers, border_sum);
    free(values);
    return ST_OK;
}
