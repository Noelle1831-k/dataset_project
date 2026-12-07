#include "common.h"

i64 met_intersection(const Placement *left, const Placement *right) {
    int left_right = left->x + left->w;
    int right_right = right->x + right->w;
    int top_bottom = left->y + left->h;
    int bottom_bottom = right->y + right->h;
    int dx = (left_right < right_right ? left_right : right_right) -
             (left->x > right->x ? left->x : right->x);
    int dy = (top_bottom < bottom_bottom ? top_bottom : bottom_bottom) -
             (left->y > right->y ? left->y : right->y);
    if (dx <= 0 || dy <= 0) {
        return 0;
    }
    return (i64)dx * dy;
}

i64 met_overlap(const Canvas *canvas) {
    i64 total = 0;
    for (int left = 0; left < canvas->count; left++) {
        for (int right = left + 1; right < canvas->count; right++) {
            total += met_intersection(&canvas->placements[left], &canvas->placements[right]);
        }
    }
    return total;
}

i64 met_percentile(const i64 *ordered, int count, int percent) {
    if (count <= 0) {
        return 0;
    }
    int index = ((count - 1) * percent) / 100;
    return ordered[index];
}

static int met_compare_areas(const void *left, const void *right) {
    i64 a = *(const i64 *)left;
    i64 b = *(const i64 *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

ErrorCode met_calculate(const Canvas *canvas, ReportStats *stats) {
    i64 *areas = NULL;
    if (canvas->count > 0) {
        areas = (i64 *)malloc((size_t)canvas->count * sizeof(i64));
        if (areas == NULL) {
            return EC_STATE;
        }
    }
    i64 total_area = 0;
    for (int index = 0; index < canvas->count; index++) {
        i64 area = (i64)canvas->placements[index].w * canvas->placements[index].h;
        areas[index] = area;
        total_area += area;
    }
    if (canvas->count > 1) {
        qsort(areas, (size_t)canvas->count, sizeof(i64), met_compare_areas);
    }
    i64 capacity = (i64)canvas->width * canvas->height;
    memset(stats, 0, sizeof(*stats));
    stats->images = canvas->count;
    stats->area = total_area;
    stats->overlap = met_overlap(canvas);
    stats->coverage_bp = total_area * 10000 / capacity;
    if (stats->coverage_bp > 10000) {
        stats->coverage_bp = 10000;
    }
    i64 overlap_bp = stats->overlap * 10000 / capacity;
    if (canvas->count > 0) {
        stats->mean_area = total_area / canvas->count;
        stats->median_area = met_percentile(areas, canvas->count, 50);
        stats->p90_area = met_percentile(areas, canvas->count, 90);
    }
    if (stats->images >= 3) {
        for (int index = 0; index < canvas->count; index++) {
            if (areas[index] > stats->mean_area * 2) {
                stats->outliers++;
            }
        }
    }
    i64 penalty = overlap_bp * 2;
    if (penalty < stats->coverage_bp) {
        stats->score = stats->coverage_bp - penalty;
    } else {
        stats->score = 0;
    }
    free(areas);
    return EC_NONE;
}

void met_print_item(const Placement *placement) {
    printf("ITEM %s x=%d y=%d w=%d h=%d rotation=%d border=%d area=%lld\n",
           placement->image_id, placement->x, placement->y, placement->w,
           placement->h, placement->rotation, placement->border,
           (long long)((i64)placement->w * placement->h));
}

void met_print_report(const char *canvas_id, const ReportStats *stats, int background) {
    printf("REPORT %s images=%lld area=%lld coverage_bp=%lld overlap=%lld "
           "mean_area=%lld median_area=%lld p90_area=%lld outliers=%lld score=%lld bg=%d\n",
           canvas_id, (long long)stats->images, (long long)stats->area,
           (long long)stats->coverage_bp, (long long)stats->overlap,
           (long long)stats->mean_area, (long long)stats->median_area,
           (long long)stats->p90_area, (long long)stats->outliers,
           (long long)stats->score, background);
}

void met_print_create(const char *canvas_id, int width, int height, int background) {
    printf("OK CREATE %s %d %d %d\n", canvas_id, width, height, background);
}

void met_print_place(const char *canvas_id, const Placement *placement) {
    printf("OK PLACE %s %s x=%d y=%d w=%d h=%d rotation=0 border=0\n",
           canvas_id, placement->image_id, placement->x, placement->y,
           placement->w, placement->h);
}

void met_print_adjust(const char *canvas_id, const char *image_id,
                      const char *field, int value) {
    printf("OK ADJUST %s %s %s=%d\n", canvas_id, image_id, field, value);
}
