#include "app.h"

int covered_total(const Canvas *canvas) {
    int total = 0;
    int cells = canvas->width * canvas->height;
    for (int at = 0; at < cells; at += 1) {
        if (canvas->owners[at] != 0) {
            total += 1;
        }
    }
    return total;
}

void color_histogram(const Canvas *canvas, int counts[256]) {
    for (int color = 0; color < 256; color += 1) {
        counts[color] = 0;
    }
    int cells = canvas->width * canvas->height;
    for (int at = 0; at < cells; at += 1) {
        if (canvas->owners[at] != 0) {
            counts[canvas->colors[at]] += 1;
        }
    }
}

int tile_area(const Canvas *canvas, int slot) {
    int total = 0;
    int cells = canvas->width * canvas->height;
    for (int at = 0; at < cells; at += 1) {
        if (canvas->owners[at] == slot) {
            total += 1;
        }
    }
    return total;
}

int used_tile_count(const Canvas *canvas) {
    int used = 0;
    for (int slot = 1; slot <= canvas->tile_count; slot += 1) {
        if (tile_area(canvas, slot) > 0) {
            used += 1;
        }
    }
    return used;
}
