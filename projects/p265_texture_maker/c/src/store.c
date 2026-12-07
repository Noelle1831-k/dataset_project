#include "app.h"

int mix_hash(int seed, int x, int y, int cell) {
    long long h = (1LL * seed * 131 + 1LL * x * 4099 + 1LL * y * 65537 + 1LL * cell * 7) % HASH_MOD;
    h = (h * 31 + 17) % HASH_MOD;
    h = (h * h + 13) % HASH_SUB;
    return (int)h;
}

int clamp_value(int value) {
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return value;
}

void canvas_init(Canvas *canvas) {
    canvas->width = 0;
    canvas->height = 0;
    canvas->grid = NULL;
}

void canvas_destroy(Canvas *canvas) {
    if (canvas->grid != NULL) {
        free(canvas->grid);
        canvas->grid = NULL;
    }
    canvas->width = 0;
    canvas->height = 0;
}

void canvas_reset(Canvas *canvas, int width, int height, int base) {
    int total = width * height;
    int filled = clamp_value(base);
    int *fresh = (int *)malloc(sizeof(int) * (size_t)total);
    if (fresh == NULL) {
        return;
    }
    for (int i = 0; i < total; i += 1) {
        fresh[i] = filled;
    }
    if (canvas->grid != NULL) {
        free(canvas->grid);
    }
    canvas->grid = fresh;
    canvas->width = width;
    canvas->height = height;
}

int canvas_index(const Canvas *canvas, int x, int y) {
    return y * canvas->width + x;
}

int canvas_get(const Canvas *canvas, int x, int y) {
    return canvas->grid[canvas_index(canvas, x, y)];
}

void canvas_put(Canvas *canvas, int x, int y, int value) {
    canvas->grid[canvas_index(canvas, x, y)] = value;
}

int canvas_pixels(const Canvas *canvas) {
    return canvas->width * canvas->height;
}
