#include "app.h"

static long long intersection_area(const Tile *first, const Tile *second) {
    long long left_a = 0;
    long long top_a = 0;
    long long right_a = 0;
    long long bottom_a = 0;
    long long left_b = 0;
    long long top_b = 0;
    long long right_b = 0;
    long long bottom_b = 0;
    tile_footprint(first, &left_a, &top_a, &right_a, &bottom_a);
    tile_footprint(second, &left_b, &top_b, &right_b, &bottom_b);
    long long left = left_a > left_b ? left_a : left_b;
    long long top = top_a > top_b ? top_a : top_b;
    long long right = right_a < right_b ? right_a : right_b;
    long long bottom = bottom_a < bottom_b ? bottom_a : bottom_b;
    if (right <= left || bottom <= top) {
        return 0;
    }
    return (right - left) * (bottom - top);
}

static int compare_area(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void command_stats(Store *store, char *out, size_t out_size) {
    Tile tiles[MAX_TILES];
    int tile_count = 0;
    store_all_tiles(store, tiles, &tile_count);
    long long areas[MAX_TILES];
    long long total = 0;
    int index = 0;
    while (index < tile_count) {
        long long area = tile_area(&tiles[index]);
        areas[index] = area;
        total += area;
        index += 1;
    }
    long long count = (long long)tile_count;
    long long canvas_area = (long long)store->width * (long long)store->height;
    long long coverage = 0;
    if (canvas_area > 0) {
        coverage = total * 10000 / canvas_area;
    }
    long long overlap = 0;
    index = 0;
    while (index < tile_count) {
        int cursor = index + 1;
        while (cursor < tile_count) {
            overlap += intersection_area(&tiles[index], &tiles[cursor]);
            cursor += 1;
        }
        index += 1;
    }
    long long min_x = 0;
    long long min_y = 0;
    long long max_x = 0;
    long long max_y = 0;
    if (tile_count > 0) {
        tile_footprint(&tiles[0], &min_x, &min_y, &max_x, &max_y);
        index = 1;
        while (index < tile_count) {
            long long left = 0;
            long long top = 0;
            long long right = 0;
            long long bottom = 0;
            tile_footprint(&tiles[index], &left, &top, &right, &bottom);
            if (left < min_x) {
                min_x = left;
            }
            if (top < min_y) {
                min_y = top;
            }
            if (right > max_x) {
                max_x = right;
            }
            if (bottom > max_y) {
                max_y = bottom;
            }
            index += 1;
        }
    }
    long long mean = 0;
    if (count > 0) {
        mean = total / count;
    }
    long long median = 0;
    if (tile_count > 0) {
        qsort(areas, (size_t)tile_count, sizeof(long long), compare_area);
        int middle = tile_count / 2;
        if (tile_count % 2 == 1) {
            median = areas[middle];
        } else {
            median = (areas[middle - 1] + areas[middle]) / 2;
        }
    }
    snprintf(out, out_size,
             "STATS %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld",
             count, total, canvas_area, coverage, overlap, min_x, min_y,
             max_x, max_y, mean, median);
}
