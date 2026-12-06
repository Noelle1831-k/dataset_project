#include "app.h"

int red_of(int packed) {
    return channel_of(packed, 16);
}

int green_of(int packed) {
    return channel_of(packed, 8);
}

int blue_of(int packed) {
    return channel_of(packed, 0);
}

int bin_id(int packed) {
    return (red_of(packed) >> 4) * 256 + (green_of(packed) >> 4) * 16 + (blue_of(packed) >> 4);
}

int occupied_bins(const int *colors, int count) {
    char seen[BIN_COUNT];
    memset(seen, 0, sizeof(seen));
    int total = 0;
    for (int i = 0; i < count; i += 1) {
        int key = bin_id(colors[i]);
        if (!seen[key]) {
            seen[key] = 1;
            total += 1;
        }
    }
    return total;
}

int luminance_of(int packed) {
    return (299 * red_of(packed) + 587 * green_of(packed) + 114 * blue_of(packed)) / 1000;
}

int *collect_colors(const Image *image, int *count_out) {
    int total = image->width * image->height;
    int *colors = (int *)malloc(sizeof(int) * (size_t)total);
    if (colors == NULL) {
        *count_out = 0;
        return NULL;
    }
    int used = 0;
    for (int i = 0; i < total; i += 1) {
        if (image->cells[i] != UNSET) {
            colors[used] = image->cells[i];
            used += 1;
        }
    }
    *count_out = used;
    return colors;
}

static int compare_int_asc(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int distinct_count(const int *colors, int count) {
    if (count == 0) {
        return 0;
    }
    int *copy = (int *)malloc(sizeof(int) * (size_t)count);
    if (copy == NULL) {
        return 0;
    }
    for (int i = 0; i < count; i += 1) {
        copy[i] = colors[i];
    }
    qsort(copy, (size_t)count, sizeof(int), compare_int_asc);
    int total = 1;
    for (int i = 1; i < count; i += 1) {
        if (copy[i] != copy[i - 1]) {
            total += 1;
        }
    }
    free(copy);
    return total;
}

void channel_totals(const int *colors, int count, long long *sums) {
    sums[0] = 0;
    sums[1] = 0;
    sums[2] = 0;
    for (int i = 0; i < count; i += 1) {
        sums[0] += red_of(colors[i]);
        sums[1] += green_of(colors[i]);
        sums[2] += blue_of(colors[i]);
    }
}

void luminance_range(const int *colors, int count, int *low, int *high) {
    if (count == 0) {
        *low = -1;
        *high = -1;
        return;
    }
    int lowest = luminance_of(colors[0]);
    int highest = lowest;
    for (int i = 1; i < count; i += 1) {
        int level = luminance_of(colors[i]);
        if (level < lowest) {
            lowest = level;
        }
        if (level > highest) {
            highest = level;
        }
    }
    *low = lowest;
    *high = highest;
}

int *rect_scan(const Image *image, int x0, int y0, int x1, int y1, int *count_out) {
    int width = x1 - x0 + 1;
    int height = y1 - y0 + 1;
    int total = width * height;
    if (total < 0) {
        total = 0;
    }
    int *found = (int *)malloc(sizeof(int) * (size_t)(total == 0 ? 1 : total));
    if (found == NULL) {
        *count_out = 0;
        return NULL;
    }
    int used = 0;
    for (int y = y0; y <= y1; y += 1) {
        for (int x = x0; x <= x1; x += 1) {
            if (in_bounds(image, x, y)) {
                int value = image->cells[cell_index(image, x, y)];
                if (value != UNSET) {
                    found[used] = value;
                    used += 1;
                }
            }
        }
    }
    *count_out = used;
    return found;
}

bool color_in_range(int packed, const int *bounds) {
    if (red_of(packed) < bounds[0] || red_of(packed) > bounds[1]) {
        return false;
    }
    if (green_of(packed) < bounds[2] || green_of(packed) > bounds[3]) {
        return false;
    }
    if (blue_of(packed) < bounds[4] || blue_of(packed) > bounds[5]) {
        return false;
    }
    return true;
}
