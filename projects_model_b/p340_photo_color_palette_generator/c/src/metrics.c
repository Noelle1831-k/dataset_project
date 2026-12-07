#include "common.h"

static int cmp_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

int64_t met_mean_lum(const Photo *photo) {
    int64_t total = 0;
    if (photo->ncolors == 0) return 0;
    for (int i = 0; i < photo->ncolors; ++i) {
        total += dom_luminance(photo->colors[i].hex);
    }
    return total / photo->ncolors;
}

void met_print_palette(const Photo *photo, const ColorRow *rows, int count,
                       const char *mode) {
    bool complement_mode = strcmp(mode, "complementary") == 0;
    printf("PALETTE id=%s mode=%s size=%d\n", photo->id, mode, count);
    for (int i = 0; i < count; ++i) {
        char output[7];
        if (complement_mode) dom_complement(rows[i].hex, output);
        else strcpy(output, rows[i].hex);
        printf("PALETTE id=%s rank=%d src=#%s out=#%s count=%" PRId64
               " hue=%d lum=%d role=%s\n",
               photo->id, i + 1, rows[i].hex, output, rows[i].count,
               dom_hue(rows[i].hex), (int)dom_luminance(rows[i].hex),
               complement_mode ? "complement" : "dominant");
    }
}

void met_print_filter(const Photo *photo, const FilterResult *result,
                      const char *order) {
    printf("FILTER id=%s sort=%s matched=%d shown=%d\n",
           photo->id, order, result->matched, result->shown);
    for (int i = 0; i < result->shown; ++i) {
        printf("COLOR id=%s hex=#%s count=%" PRId64 " hue=%d lum=%d\n",
               photo->id, result->rows[i].hex, result->rows[i].count,
               result->rows[i].hue, result->rows[i].lum);
    }
}

void met_print_inspect(const Photo *photo) {
    int lums[MAX_COLORS];
    int count = photo->ncolors;
    int64_t median = 0;
    int low = 0, high = 0;
    char dominant[8] = "none";
    int64_t best = -1;
    for (int i = 0; i < count; ++i) {
        lums[i] = (int)dom_luminance(photo->colors[i].hex);
        if (photo->colors[i].count > best ||
            (photo->colors[i].count == best &&
             strcmp(photo->colors[i].hex, dominant + 1) < 0)) {
            best = photo->colors[i].count;
            snprintf(dominant, sizeof(dominant), "#%s", photo->colors[i].hex);
        }
    }
    if (count > 0) {
        qsort(lums, (size_t)count, sizeof(int), cmp_int);
        low = lums[0];
        high = lums[count - 1];
        median = count % 2 ? lums[count / 2] :
                 (lums[count / 2 - 1] + lums[count / 2]) / 2;
    }
    printf("INSPECT id=%s name=%s unique=%d total=%" PRId64
           " mean_lum=%" PRId64 " median_lum=%" PRId64
           " min_lum=%d max_lum=%d dominant=%s\n",
           photo->id, photo->name, count, photo->total, met_mean_lum(photo),
           median, low, high, dominant);
}

void met_print_leaderboard(const RankRow *rows, int count) {
    printf("LEADERBOARD count=%d\n", count);
    for (int i = 0; i < count; ++i) {
        printf("RANK pos=%d id=%s name=%s unique=%" PRId64 " total=%" PRId64
               " score=%" PRId64 "\n",
               i + 1, rows[i].id, rows[i].name, rows[i].unique,
               rows[i].total, rows[i].score);
    }
}
