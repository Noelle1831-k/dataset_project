#include "common.h"

static int compare_lum(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a == b) {
        return 0;
    }
    return a < b ? -1 : 1;
}

Summary met_rollup(const ColorList *list) {
    Summary summary;
    memset(&summary, 0, sizeof(summary));
    summary.dominant = -1;
    summary.count = list->count;
    if (list->count == 0) {
        return summary;
    }
    int64_t luminance_sum = 0;
    int64_t histogram[16] = {0};
    int64_t luminances[MAX_COLORS];
    for (int i = 0; i < list->count; i++) {
        const Color *color = &list->items[i];
        summary.total += color->weight;
        luminance_sum += color->lum;
        histogram[color->bucket] += color->weight;
        luminances[i] = color->lum;
    }
    qsort(luminances, (size_t)list->count, sizeof(int64_t), compare_lum);
    summary.mean = luminance_sum / summary.count;
    summary.median = luminances[(list->count - 1) / 2];
    int64_t best = -1;
    for (int bucket = 0; bucket < 16; bucket++) {
        if (histogram[bucket] > best) {
            best = histogram[bucket];
            summary.dominant = bucket;
        }
    }
    return summary;
}

void met_render_palette(const char *project_id, const ColorList *selected,
                        char *buffer, size_t cap) {
    size_t used = 0;
    buffer[0] = '\0';
    for (int i = 0; i < selected->count; i++) {
        char triplet[32];
        dom_color_triplet(&selected->items[i], triplet, sizeof(triplet));
        int written = snprintf(buffer + used, cap - used, "%s%s",
                               i == 0 ? "" : ",", triplet);
        if (written > 0) {
            used += (size_t)written;
        }
    }
    if (selected->count == 0) {
        snprintf(buffer, cap, "-");
    }
    char prefix[64];
    snprintf(prefix, sizeof(prefix), "PALETTE %s %d ", project_id,
             selected->count);
    char body[OUT_LINE_MAX];
    snprintf(body, sizeof(body), "%s", buffer);
    snprintf(buffer, cap, "%s%s", prefix, body);
}

void met_render_metrics(const Summary *summary, char *buffer, size_t cap) {
    snprintf(buffer, cap, "METRICS %" PRId64 " %" PRId64 " %" PRId64
             " %" PRId64 " %" PRId64,
             summary->count, summary->total, summary->mean, summary->median,
             summary->dominant);
}
