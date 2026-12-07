#include "app.hpp"

bool resolve_region(const Canvas *canvas, const vector<string> &args,
                    Region &region, string &err) {
    if (canvas == NULL) {
        err = "ERR NO_CANVAS";
        return false;
    }
    if (args.size() < 4) {
        err = "ERR ARG";
        return false;
    }
    int x0 = 0;
    int y0 = 0;
    int x1 = 0;
    int y1 = 0;
    if (!int_arg(args, 0, x0) || !int_arg(args, 1, y0) ||
        !int_arg(args, 2, x1) || !int_arg(args, 3, y1)) {
        err = "ERR ARG";
        return false;
    }
    if (!valid_coord(x0, canvas->width) || !valid_coord(x1, canvas->width)) {
        err = "ERR RANGE";
        return false;
    }
    if (!valid_coord(y0, canvas->height) || !valid_coord(y1, canvas->height)) {
        err = "ERR RANGE";
        return false;
    }
    if (x0 > x1 || y0 > y1) {
        err = "ERR RANGE";
        return false;
    }
    region.x0 = x0;
    region.y0 = y0;
    region.x1 = x1;
    region.y1 = y1;
    err = "";
    return true;
}

vector<int> scan_region(const Canvas &canvas, const Region &region) {
    vector<int> values;
    int y = region.y0;
    while (y <= region.y1) {
        int row = y * canvas.width;
        int x = region.x0;
        while (x <= region.x1) {
            values.push_back(canvas.grid[static_cast<size_t>(row + x)]);
            x += 1;
        }
        y += 1;
    }
    return values;
}

bool range_stat(const Canvas &canvas, const Region &region,
                int &out_min, int &out_max, int &out_sum, int &out_count) {
    vector<int> values = scan_region(canvas, region);
    if (values.empty()) {
        return false;
    }
    int low = values[0];
    int high = values[0];
    int total = 0;
    for (size_t i = 0; i < values.size(); i += 1) {
        int value = values[i];
        total += value;
        if (value < low) {
            low = value;
        }
        if (value > high) {
            high = value;
        }
    }
    out_min = low;
    out_max = high;
    out_sum = total;
    out_count = static_cast<int>(values.size());
    return true;
}

void seam_metrics(const Canvas &canvas, int &out_h, int &out_v) {
    int horizontal = 0;
    int vertical = 0;
    int total = canvas.pixel_count();
    for (int row = 0; row < total; row += canvas.width) {
        horizontal += abs(canvas.grid[static_cast<size_t>(row)] -
                          canvas.grid[static_cast<size_t>(row + canvas.width - 1)]);
    }
    int bottom = (canvas.height - 1) * canvas.width;
    for (int x = 0; x < canvas.width; x += 1) {
        vertical += abs(canvas.grid[static_cast<size_t>(x)] -
                        canvas.grid[static_cast<size_t>(bottom + x)]);
    }
    out_h = horizontal;
    out_v = vertical;
}
