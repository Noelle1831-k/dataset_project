#include "app.h"

int resolve_region(const Canvas *canvas, char **args, int argc, Region *region,
                   const char **err) {
    if (canvas == NULL) {
        *err = "ERR NO_CANVAS";
        return 0;
    }
    if (argc < 4) {
        *err = "ERR ARG";
        return 0;
    }
    int x0 = 0;
    int y0 = 0;
    int x1 = 0;
    int y1 = 0;
    if (!int_arg(args, argc, 0, &x0) || !int_arg(args, argc, 1, &y0) ||
        !int_arg(args, argc, 2, &x1) || !int_arg(args, argc, 3, &y1)) {
        *err = "ERR ARG";
        return 0;
    }
    if (!valid_coord(x0, canvas->width) || !valid_coord(x1, canvas->width)) {
        *err = "ERR RANGE";
        return 0;
    }
    if (!valid_coord(y0, canvas->height) || !valid_coord(y1, canvas->height)) {
        *err = "ERR RANGE";
        return 0;
    }
    if (x0 > x1 || y0 > y1) {
        *err = "ERR RANGE";
        return 0;
    }
    region->x0 = x0;
    region->y0 = y0;
    region->x1 = x1;
    region->y1 = y1;
    *err = NULL;
    return 1;
}

int range_stat(const Canvas *canvas, const Region *region, int *out_min,
               int *out_max, int *out_sum, int *out_count) {
    int low = 0;
    int high = 0;
    int total = 0;
    int count = 0;
    for (int y = region->y0; y <= region->y1; y += 1) {
        int row = y * canvas->width;
        for (int x = region->x0; x <= region->x1; x += 1) {
            int value = canvas->grid[row + x];
            if (count == 0) {
                low = value;
                high = value;
            } else if (value < low) {
                low = value;
            } else if (value > high) {
                high = value;
            }
            total += value;
            count += 1;
        }
    }
    if (count == 0) {
        return 0;
    }
    *out_min = low;
    *out_max = high;
    *out_sum = total;
    *out_count = count;
    return 1;
}

void seam_metrics(const Canvas *canvas, int *out_h, int *out_v) {
    int horizontal = 0;
    int vertical = 0;
    int total = canvas_pixels(canvas);
    for (int row = 0; row < total; row += canvas->width) {
        int diff = canvas->grid[row] - canvas->grid[row + canvas->width - 1];
        if (diff < 0) {
            diff = -diff;
        }
        horizontal += diff;
    }
    int bottom = (canvas->height - 1) * canvas->width;
    for (int x = 0; x < canvas->width; x += 1) {
        int diff = canvas->grid[x] - canvas->grid[bottom + x];
        if (diff < 0) {
            diff = -diff;
        }
        vertical += diff;
    }
    *out_h = horizontal;
    *out_v = vertical;
}
