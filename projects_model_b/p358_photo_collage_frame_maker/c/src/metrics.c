#include "common.h"

static int64_t median_of(const int64_t values[], int count) {
    if (count == 0) return 0;
    int middle = count / 2;
    if (count % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

static int64_t percentile90_of(const int64_t values[], int count) {
    if (count == 0) return 0;
    int64_t rank = (90 * (int64_t)count + 99) / 100 - 1;
    if (rank < 0) rank = 0;
    return values[rank];
}

void met_report(const Registry *reg) {
    Photo photos[MAX_ITEMS];
    int total_count = reg_collect(reg, photos);
    Photo placed[MAX_ITEMS];
    int placed_count = 0;
    int64_t scales[MAX_ITEMS];
    int64_t total_area = 0;
    for (int i = 0; i < total_count; ++i) {
        if (photos[i].placed) {
            placed[placed_count] = photos[i];
            scales[placed_count] = photos[i].scale_bp;
            total_area += dom_visible_area(&photos[i]);
            ++placed_count;
        }
    }
    for (int i = 1; i < placed_count; ++i) {
        int64_t key = scales[i];
        int j = i - 1;
        while (j >= 0 && scales[j] > key) {
            scales[j + 1] = scales[j];
            --j;
        }
        scales[j + 1] = key;
    }
    int64_t mean_scale = 0;
    if (placed_count > 0) {
        int64_t sum = 0;
        for (int i = 0; i < placed_count; ++i) sum += scales[i];
        mean_scale = sum / placed_count;
    }
    int layer_used[10] = {0};
    int layer_count = 0;
    int64_t outliers = 0;
    for (int i = 0; i < placed_count; ++i) {
        if (!layer_used[placed[i].layer]) {
            layer_used[placed[i].layer] = 1;
            ++layer_count;
        }
        if (scales[i] < 5000 || scales[i] > 15000) ++outliers;
    }
    int top = -1;
    for (int i = 0; i < placed_count; ++i) {
        if (top < 0 || dom_visible_area(&placed[i]) > dom_visible_area(&placed[top])
            || (dom_visible_area(&placed[i]) == dom_visible_area(&placed[top])
                && strcmp(placed[i].id, placed[top].id) < 0)) top = i;
    }
    int frame_counts[5] = {0};
    for (int i = 0; i < total_count; ++i) ++frame_counts[photos[i].frame];
    printf("REPORT items=%d placed=%d layers=%d coverage_bp=%" PRId64 " mean_scale=%" PRId64
           " median_scale=%" PRId64 " p90_scale=%" PRId64 " outliers=%" PRId64 "\n",
           total_count, placed_count, layer_count, total_area * 10000 / (CANVAS * CANVAS),
           mean_scale, median_of(scales, placed_count),
           percentile90_of(scales, placed_count), outliers);
    if (top < 0) printf("TOP none\n");
    else printf("TOP id=%s area=%" PRId64 "\n", placed[top].id, dom_visible_area(&placed[top]));
    printf("FRAMES NONE=%d OAK=%d GOLD=%d FILM=%d LINEN=%d\n",
           frame_counts[FR_NONE], frame_counts[FR_OAK], frame_counts[FR_GOLD],
           frame_counts[FR_FILM], frame_counts[FR_LINEN]);
}
