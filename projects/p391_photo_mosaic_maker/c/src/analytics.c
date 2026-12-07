#include "app.h"

Stats summarize(const Canvas *canvas) {
    Stats data;
    int counts[256];
    data.cells = canvas->width * canvas->height;
    data.covered = covered_total(canvas);
    data.coverage_bp = data.cells > 0 ? (10000 * data.covered) / data.cells : 0;
    color_histogram(canvas, counts);
    int total_color = 0;
    for (int color = 0; color < 256; color += 1) {
        total_color += color * counts[color];
    }
    data.mean_color = data.covered > 0 ? total_color / data.covered : 0;
    data.median_color = 0;
    if (data.covered > 0) {
        int target = (data.covered - 1) / 2;
        int accumulated = 0;
        for (int color = 0; color < 256; color += 1) {
            accumulated += counts[color];
            if (accumulated > target) {
                data.median_color = color;
                break;
            }
        }
    }
    data.dominant_color = 0;
    int dominant_count = -1;
    for (int color = 0; color < 256; color += 1) {
        if (counts[color] > dominant_count) {
            dominant_count = counts[color];
            data.dominant_color = color;
        }
    }
    data.tiles = used_tile_count(canvas);
    data.style = canvas->style;
    return data;
}

void command_stats(Engine *engine, char tokens[MAX_TOKENS][TOKEN_MAX], int count, Output *out) {
    (void)tokens;
    if (!engine->active) {
        output_add(out, "ERR NO_CANVAS");
        return;
    }
    if (count != 1) {
        output_add(out, "ERR SYNTAX");
        return;
    }
    Stats data = summarize(&engine->canvas);
    output_add(out, "OK STATS cells=%d covered=%d coverage_bp=%d tiles=%d mean_color=%d median_color=%d dominant_color=%d style=%d",
        data.cells, data.covered, data.coverage_bp, data.tiles, data.mean_color,
        data.median_color, data.dominant_color, data.style);
}
