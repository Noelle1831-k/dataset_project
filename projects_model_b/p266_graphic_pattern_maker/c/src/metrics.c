#include "common.h"

static int64_t mean_of(const int64_t *values, int count)
{
    if (count == 0) return 0;
    int64_t total = 0;
    for (int i = 0; i < count; i += 1) total += values[i];
    return total / count;
}

static int compare_ints(const void *left, const void *right)
{
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

static int64_t median_of(int64_t *values, int count)
{
    if (count == 0) return 0;
    qsort(values, (size_t)count, sizeof(int64_t), compare_ints);
    if (count % 2 == 1) return values[count / 2];
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

static int64_t p90_of(int64_t *values, int count)
{
    if (count == 0) return 0;
    qsort(values, (size_t)count, sizeof(int64_t), compare_ints);
    int index = (9 * count + 9) / 10 - 1;
    return values[index < 0 ? 0 : index];
}

int met_report(const Pattern *items, int count, char lines[3][MAX_OUTPUT])
{
    if (count == 0) {
        snprintf(lines[0], MAX_OUTPUT, "REPORT total=0");
        snprintf(lines[1], MAX_OUTPUT, "REPORT scale_mean=0 scale_median=0 opacity_mean=0 opacity_p90=0 score_mean=0 high_impact=0 low_opacity=0");
        snprintf(lines[2], MAX_OUTPUT, "REPORT top_motif=none");
        return 3;
    }
    int64_t scales[MAX_PATTERNS], opacities[MAX_PATTERNS], scores[MAX_PATTERNS];
    int64_t high = 0, low = 0;
    int motif_counts[4] = {0, 0, 0, 0};
    static const char *const motifs[] = {"dot", "grid", "stripe", "wave"};
    for (int i = 0; i < count; i += 1) {
        scales[i] = items[i].scale;
        opacities[i] = items[i].opacity;
        scores[i] = items[i].score;
        if (items[i].score >= 3600) high += 1;
        if (items[i].opacity < 1000) low += 1;
        for (int m = 0; m < 4; m += 1) if (strcmp(items[i].motif, motifs[m]) == 0) motif_counts[m] += 1;
    }
    int best = 0;
    for (int m = 1; m < 4; m += 1) if (motif_counts[m] > motif_counts[best]) best = m;
    snprintf(lines[0], MAX_OUTPUT, "REPORT total=%d", count);
    snprintf(lines[1], MAX_OUTPUT,
             "REPORT scale_mean=%" PRId64 " scale_median=%" PRId64 " opacity_mean=%" PRId64
             " opacity_p90=%" PRId64 " score_mean=%" PRId64 " high_impact=%" PRId64 " low_opacity=%" PRId64,
             mean_of(scales, count), median_of(scales, count), mean_of(opacities, count),
             p90_of(opacities, count), mean_of(scores, count), high, low);
    snprintf(lines[2], MAX_OUTPUT, "REPORT top_motif=%s", motifs[best]);
    return 3;
}

void met_item(const Pattern *pattern, char *out, size_t cap)
{
    snprintf(out, cap, "ITEM id=%s motif=%s scale=%" PRId64 " rotation=%" PRId64
             " opacity=%" PRId64 " blend=%s tiles=%" PRId64 " rev=%" PRId64 " score=%" PRId64,
             pattern->id, pattern->motif, pattern->scale, pattern->rotation, pattern->opacity,
             pattern->blend, pattern->tiles, pattern->rev, pattern->score);
}
