#include "app.h"

#define BUCKET_TOTAL 512

typedef struct {
    int count;
    int key;
    int r;
    int g;
    int b;
} Row;

static int row_compare(const void *left, const void *right)
{
    const Row *a = (const Row *)left;
    const Row *b = (const Row *)right;
    if (a->count != b->count) {
        return a->count > b->count ? -1 : 1;
    }
    if (a->key != b->key) {
        return a->key < b->key ? -1 : 1;
    }
    return 0;
}

static int bucket_index(const Color *color)
{
    int r = color->r >> 5;
    int g = color->g >> 5;
    int b = color->b >> 5;
    if (r > 7) {
        r = 7;
    }
    if (g > 7) {
        g = 7;
    }
    if (b > 7) {
        b = 7;
    }
    return r * 64 + g * 8 + b;
}

int build_palette(const Color *colors, int count, int limit, PaletteEntry *out)
{
    int cells[BUCKET_TOTAL][4];
    Row rows[BUCKET_TOTAL];
    int row_count = 0;
    int written = 0;
    if (limit <= 0 || count <= 0) {
        return 0;
    }
    memset(cells, 0, sizeof(cells));
    for (int i = 0; i < count; i += 1) {
        int key = bucket_index(&colors[i]);
        cells[key][0] += 1;
        cells[key][1] += colors[i].r;
        cells[key][2] += colors[i].g;
        cells[key][3] += colors[i].b;
    }
    for (int key = 0; key < BUCKET_TOTAL; key += 1) {
        if (cells[key][0] <= 0) {
            continue;
        }
        Row row;
        row.count = cells[key][0];
        row.key = key;
        row.r = trunc_div(cells[key][1], row.count);
        row.g = trunc_div(cells[key][2], row.count);
        row.b = trunc_div(cells[key][3], row.count);
        rows[row_count] = row;
        row_count += 1;
    }
    qsort(rows, (size_t)row_count, sizeof(Row), row_compare);
    for (int i = 0; i < row_count; i += 1) {
        if (i >= limit) {
            break;
        }
        out[written].r = rows[i].r;
        out[written].g = rows[i].g;
        out[written].b = rows[i].b;
        out[written].count = rows[i].count;
        written += 1;
    }
    return written;
}
