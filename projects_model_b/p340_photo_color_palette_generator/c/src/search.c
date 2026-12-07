#include "common.h"

static int cmp_count(const void *left, const void *right) {
    const ColorRow *a = (const ColorRow *)left;
    const ColorRow *b = (const ColorRow *)right;
    if (a->count != b->count) return a->count > b->count ? -1 : 1;
    return strcmp(a->hex, b->hex);
}

static int cmp_lum(const void *left, const void *right) {
    const ColorRow *a = (const ColorRow *)left;
    const ColorRow *b = (const ColorRow *)right;
    if (a->lum != b->lum) return a->lum < b->lum ? -1 : 1;
    if (a->hue != b->hue) return a->hue < b->hue ? -1 : 1;
    return strcmp(a->hex, b->hex);
}

static int cmp_hue(const void *left, const void *right) {
    const ColorRow *a = (const ColorRow *)left;
    const ColorRow *b = (const ColorRow *)right;
    if (a->hue != b->hue) return a->hue < b->hue ? -1 : 1;
    if (a->lum != b->lum) return a->lum < b->lum ? -1 : 1;
    return strcmp(a->hex, b->hex);
}

static int cmp_hex(const void *left, const void *right) {
    const ColorRow *a = (const ColorRow *)left;
    const ColorRow *b = (const ColorRow *)right;
    return strcmp(a->hex, b->hex);
}

static int cmp_rank(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->unique != b->unique) return a->unique > b->unique ? -1 : 1;
    if (a->total != b->total) return a->total > b->total ? -1 : 1;
    return strcmp(a->id, b->id);
}

int srch_top_colors(const Photo *photo, int limit, ColorRow *rows) {
    int count = photo->ncolors;
    for (int i = 0; i < count; ++i) {
        strcpy(rows[i].hex, photo->colors[i].hex);
        rows[i].count = photo->colors[i].count;
        rows[i].lum = 0;
        rows[i].hue = 0;
    }
    qsort(rows, (size_t)count, sizeof(ColorRow), cmp_count);
    return count < limit ? count : limit;
}

void srch_filter(const Photo *photo, int low, int high, const char *order,
                 int limit, FilterResult *result) {
    int count = 0;
    for (int i = 0; i < photo->ncolors; ++i) {
        int lum = (int)dom_luminance(photo->colors[i].hex);
        if (lum < low || lum > high) continue;
        strcpy(result->rows[count].hex, photo->colors[i].hex);
        result->rows[count].count = photo->colors[i].count;
        result->rows[count].lum = lum;
        result->rows[count].hue = dom_hue(photo->colors[i].hex);
        count += 1;
    }
    if (strcmp(order, "count") == 0) {
        qsort(result->rows, (size_t)count, sizeof(ColorRow), cmp_count);
    } else if (strcmp(order, "lum") == 0) {
        qsort(result->rows, (size_t)count, sizeof(ColorRow), cmp_lum);
    } else if (strcmp(order, "hue") == 0) {
        qsort(result->rows, (size_t)count, sizeof(ColorRow), cmp_hue);
    } else {
        qsort(result->rows, (size_t)count, sizeof(ColorRow), cmp_hex);
    }
    result->matched = count;
    result->shown = count < limit ? count : limit;
}

int srch_leaderboard(const Registry *reg, int limit, RankRow *rows) {
    int count = 0;
    for (int i = 0; i < reg->used; ++i) {
        const Photo *photo = &reg->photos[i];
        if (!photo->active) continue;
        strcpy(rows[count].id, photo->id);
        strcpy(rows[count].name, photo->name);
        rows[count].unique = photo->ncolors;
        rows[count].total = photo->total;
        rows[count].score = (int64_t)photo->ncolors * 1000 +
                            (photo->total < 999999 ? photo->total : 999999);
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), cmp_rank);
    return count < limit ? count : limit;
}
