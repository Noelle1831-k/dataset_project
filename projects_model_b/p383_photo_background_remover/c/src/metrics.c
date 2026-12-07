/* Statistical rollups and canonical output formatting. */

#include "common.h"

void out_reset(Output *out)
{
    out->count = 0;
}

void out_add(Output *out, const char *text)
{
    if (out->count >= OUT_MAX_LINES) {
        return;
    }
    snprintf(out->lines[out->count], OUT_LINE_CAP, "%s", text);
    out->count += 1;
}

int met_subject_count(const Photo *photo)
{
    size_t pixels = (size_t)photo->w * (size_t)photo->h;
    int total = 0;
    for (size_t i = 0; i < pixels; ++i) {
        if (photo->masks[i] == 1) {
            total += 1;
        }
    }
    return total;
}

int met_removed_count(const Photo *photo)
{
    size_t pixels = (size_t)photo->w * (size_t)photo->h;
    int total = 0;
    for (size_t i = 0; i < pixels; ++i) {
        if (photo->colors[i] == TRANSPARENT_COLOR) {
            total += 1;
        }
    }
    return total;
}

int64_t met_coverage_bp(const Photo *photo)
{
    int64_t pixels = (int64_t)photo->w * photo->h;
    if (pixels == 0) {
        return 0;
    }
    return (int64_t)met_subject_count(photo) * 10000 / pixels;
}

static int compare_values(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

int met_subject_colors(const Photo *photo, int64_t *values, int cap)
{
    size_t pixels = (size_t)photo->w * (size_t)photo->h;
    int used = 0;
    for (size_t i = 0; i < pixels; ++i) {
        if (photo->masks[i] == 1 && photo->colors[i] >= 0 && used < cap) {
            values[used] = photo->colors[i];
            used += 1;
        }
    }
    qsort(values, (size_t)used, sizeof(int64_t), compare_values);
    return used;
}

int64_t met_mean(const Photo *photo)
{
    int64_t values[MAX_PIXELS];
    int used = met_subject_colors(photo, values, MAX_PIXELS);
    int64_t total = 0;
    if (used == 0) {
        return 0;
    }
    for (int i = 0; i < used; ++i) {
        total += values[i];
    }
    return total / used;
}

int64_t met_percentile(const Photo *photo, int pct)
{
    int64_t values[MAX_PIXELS];
    int used = met_subject_colors(photo, values, MAX_PIXELS);
    if (used == 0) {
        return 0;
    }
    int index = used * pct / 100;
    if (index >= used) {
        index = used - 1;
    }
    return values[index];
}

bool met_bbox(const Photo *photo, int *x0, int *y0, int *x1, int *y1)
{
    int min_x = photo->w;
    int min_y = photo->h;
    int max_x = -1;
    int max_y = -1;
    for (int y = 0; y < photo->h; ++y) {
        for (int x = 0; x < photo->w; ++x) {
            if (photo->masks[dom_index(photo, x, y)] != 1) {
                continue;
            }
            if (x < min_x) min_x = x;
            if (y < min_y) min_y = y;
            if (x > max_x) max_x = x;
            if (y > max_y) max_y = y;
        }
    }
    if (max_x < 0) {
        return false;
    }
    *x0 = min_x;
    *y0 = min_y;
    *x1 = max_x;
    *y1 = max_y;
    return true;
}

void met_render_inspect(const Photo *photo, char *line, size_t cap)
{
    int x0 = 0;
    int y0 = 0;
    int x1 = 0;
    int y1 = 0;
    char box[64];
    if (met_bbox(photo, &x0, &y0, &x1, &y1)) {
        snprintf(box, sizeof(box), "%d,%d,%d,%d", x0, y0, x1, y1);
    } else {
        snprintf(box, sizeof(box), "none");
    }
    snprintf(line, cap,
             "OK INSPECT %s w=%d h=%d subject=%d coverage=%" PRId64
             " removed=%d mean=%" PRId64 " p50=%" PRId64 " p90=%" PRId64
             " bbox=%s",
             photo->id, photo->w, photo->h, met_subject_count(photo),
             met_coverage_bp(photo), met_removed_count(photo), met_mean(photo),
             met_percentile(photo, 50), met_percentile(photo, 90), box);
}
