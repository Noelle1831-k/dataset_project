#include "common.h"

static int met_compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

const char *met_density(int64_t coverage) {
    if (coverage >= 10000) {
        return "SATURATED";
    }
    if (coverage >= 5000) {
        return "DENSE";
    }
    if (coverage >= 1000) {
        return "NORMAL";
    }
    if (coverage > 0) {
        return "SPARSE";
    }
    return "EMPTY";
}

int64_t met_total(const Placement *placements, int count) {
    int64_t total = 0;
    for (int index = 0; index < count; index++) {
        total += dom_area_bps(&placements[index]);
    }
    return total;
}

int64_t met_mean(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int index = 0; index < count; index++) {
        total += values[index];
    }
    return total / (int64_t)count;
}

int64_t met_median(int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), met_compare_i64);
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

int met_outliers(const int64_t *values, int count, int64_t mean) {
    int total = 0;
    for (int index = 0; index < count; index++) {
        if (values[index] > mean * 3) {
            total++;
        }
    }
    return total;
}

void met_render_motif(char *buffer, size_t cap, const Motif *motif) {
    snprintf(buffer, cap, "MOTIF id=%s kind=%s w=%d h=%d ink=%d area=%d",
             motif->ident, motif->kind, motif->width, motif->height, motif->ink,
             motif->area);
}

void met_report(const Panel *panel, int top_k) {
    int64_t values[MAX_SLOTS];
    int count = panel->count;
    for (int index = 0; index < count; index++) {
        values[index] = dom_area_bps(&panel->placements[index]);
    }
    int64_t total = met_total(panel->placements, count);
    int64_t coverage = total / dom_panel_area(panel);
    int64_t mean = met_mean(values, count);
    Placement ranked[MAX_SLOTS];
    int ranked_count = 0;
    srch_top_placements(panel->placements, count, top_k, ranked, &ranked_count);
    printf("OK REPORT panel=%s w=%d h=%d placements=%d area_bps=%" PRId64
           " coverage_bps=%" PRId64 " density=%s mean_area_bps=%" PRId64
           " median_area_bps=%" PRId64 " outliers=%d top_n=%d\n",
           panel->name, panel->width, panel->height, count, total, coverage,
           met_density(coverage), mean, met_median(values, count),
           met_outliers(values, count, mean), ranked_count);
    for (int index = 0; index < ranked_count; index++) {
        int64_t area = dom_area_bps(&ranked[index]);
        int64_t share = total == 0 ? 0 : (area * 10000) / total;
        printf("TOP rank=%d slot=%d motif=%s area_bps=%" PRId64
               " share_bps=%" PRId64 "\n",
               index + 1, ranked[index].slot, ranked[index].motif, area, share);
    }
}
