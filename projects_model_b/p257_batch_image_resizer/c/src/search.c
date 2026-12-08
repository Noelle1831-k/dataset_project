#include "common.h"

static int srch_compare(const void *left, const void *right) {
    const ImageRecord *a = (const ImageRecord *)left;
    const ImageRecord *b = (const ImageRecord *)right;
    int64_t area_a = dom_area(a);
    int64_t area_b = dom_area(b);
    if (area_a < area_b) {
        return 1;
    }
    if (area_a > area_b) {
        return -1;
    }
    return strcmp(a->id, b->id);
}

int srch_filter(const ImageRecord *records, size_t count, const char *fmt,
                int64_t min_w, int64_t min_h, ImageRecord **rows, size_t *row_count) {
    *rows = NULL;
    *row_count = 0;
    if (count == 0) {
        return 1;
    }
    ImageRecord *picked = (ImageRecord *)malloc(count * sizeof(ImageRecord));
    if (picked == NULL) {
        return 0;
    }
    size_t used = 0;
    for (size_t i = 0; i < count; i++) {
        int64_t width = 0;
        int64_t height = 0;
        dom_effective_size(&records[i], &width, &height);
        if (strcmp(fmt, "ANY") != 0 && strcmp(records[i].fmt, fmt) != 0) {
            continue;
        }
        if (width < min_w || height < min_h) {
            continue;
        }
        picked[used] = records[i];
        used++;
    }
    if (used > 1) {
        qsort(picked, used, sizeof(ImageRecord), srch_compare);
    }
    *rows = picked;
    *row_count = used;
    return 1;
}

int srch_leaderboard(const ImageRecord *records, size_t count, int64_t limit,
                     ImageRecord **rows, size_t *row_count) {
    if (!srch_filter(records, count, "ANY", 0, 0, rows, row_count)) {
        return 0;
    }
    if ((int64_t)*row_count > limit) {
        *row_count = (size_t)limit;
    }
    return 1;
}
