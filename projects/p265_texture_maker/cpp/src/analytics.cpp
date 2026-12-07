#include "app.hpp"

int integer_mean(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

int palette_spread(const Canvas &canvas) {
    vector<int> counts = color_counts(canvas);
    int distinct = 0;
    for (int value = 0; value < 256; value += 1) {
        if (counts[static_cast<size_t>(value)] > 0) {
            distinct += 1;
        }
    }
    return distinct;
}

string stats_report(const Canvas *canvas) {
    if (canvas == NULL) {
        return "ERR NO_CANVAS";
    }
    int total = 0;
    for (size_t i = 0; i < canvas->grid.size(); i += 1) {
        total += canvas->grid[i];
    }
    int count = canvas->pixel_count();
    int distinct = palette_spread(*canvas);
    int seam_h = 0;
    int seam_v = 0;
    seam_metrics(*canvas, seam_h, seam_v);
    return "STATS " + to_string(canvas->width) + " " + to_string(canvas->height) +
           " " + to_string(total) + " " + to_string(integer_mean(total, count)) +
           " " + to_string(distinct) + " " + to_string(seam_h) + " " +
           to_string(seam_v);
}

string region_report(const Canvas &canvas, const Region &region) {
    int low = 0;
    int high = 0;
    int total = 0;
    int count = 0;
    if (!range_stat(canvas, region, low, high, total, count)) {
        return "ERR RANGE";
    }
    return "STAT " + to_string(low) + " " + to_string(high) + " " +
           to_string(integer_mean(total, count)) + " " + to_string(total) + " " +
           to_string(count);
}
