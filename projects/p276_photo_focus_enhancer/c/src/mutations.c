#include "app.h"

void command_load(Store *store, const char *ident, long long w, long long h, long long seed) {
    if (!valid_id(ident)) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (w < 1 || h < 1 || w > MAX_DIM || h > MAX_DIM || w * h > MAX_PIXELS) {
        printf("ERR SIZE\n");
        return;
    }
    if (seed < 0 || seed > 1000000000LL) {
        printf("ERR SEED\n");
        return;
    }
    const char *problem = store_create(store, ident, (int)w, (int)h, (int)seed);
    if (problem != NULL) {
        printf("ERR %s\n", problem);
        return;
    }
    printf("OK %s %lld %lld\n", ident, w, h);
}

void command_set(Store *store, const char *ident, long long x, long long y, long long value) {
    Image *image = store_get(store, ident);
    if (image == NULL) {
        printf("ERR NO_IMAGE\n");
        return;
    }
    if (x < 0 || x >= image->w || y < 0 || y >= image->h) {
        printf("ERR RANGE\n");
        return;
    }
    if (value < 0 || value > 255) {
        printf("ERR VALUE\n");
        return;
    }
    if (image->history_count >= MAX_HISTORY) {
        printf("ERR HISTORY\n");
        return;
    }
    int index = pixel_index(image, (int)x, (int)y);
    int old = image->pixels[index];
    if (!push_snapshot(image)) {
        printf("ERR HISTORY\n");
        return;
    }
    image->pixels[index] = (int)value;
    printf("OK %s %lld %lld %d %lld\n", ident, x, y, old, value);
}

long long *build_integral(const int *pixels, int w, int h) {
    int stride = w + 1;
    size_t cells = (size_t)stride * (size_t)(h + 1);
    long long *prefix = (long long *)calloc(cells, sizeof(long long));
    if (prefix == NULL) {
        return NULL;
    }
    for (int y = 1; y <= h; y += 1) {
        long long row_total = 0;
        for (int x = 1; x <= w; x += 1) {
            row_total += pixels[(y - 1) * w + (x - 1)];
            prefix[y * stride + x] = prefix[(y - 1) * stride + x] + row_total;
        }
    }
    return prefix;
}

long long square_sum(const long long *prefix, int stride, int x0, int y0, int x1, int y1) {
    return prefix[(y1 + 1) * stride + (x1 + 1)]
        - prefix[y0 * stride + (x1 + 1)]
        - prefix[(y1 + 1) * stride + x0]
        + prefix[y0 * stride + x0];
}

void command_enhance(Store *store, const char *ident, long long radius, long long strength) {
    Image *image = store_get(store, ident);
    if (image == NULL) {
        printf("ERR NO_IMAGE\n");
        return;
    }
    if (radius < 1 || radius > 3) {
        printf("ERR RADIUS\n");
        return;
    }
    if (strength < 0 || strength > 400) {
        printf("ERR STRENGTH\n");
        return;
    }
    if (strength > 0 && image->history_count >= MAX_HISTORY) {
        printf("ERR HISTORY\n");
        return;
    }
    int width = image->w;
    int height = image->h;
    int size = width * height;
    long long *prefix = build_integral(image->pixels, width, height);
    if (prefix == NULL) {
        printf("ERR MEMORY\n");
        return;
    }
    int *enhanced = (int *)malloc((size_t)size * sizeof(int));
    if (enhanced == NULL) {
        free(prefix);
        printf("ERR MEMORY\n");
        return;
    }
    int r = (int)radius;
    int amount = (int)strength;
    int stride = width + 1;
    int changed = 0;
    long long total_sum = 0;
    for (int y = 0; y < height; y += 1) {
        for (int x = 0; x < width; x += 1) {
            int x0 = x - r;
            if (x0 < 0) {
                x0 = 0;
            }
            int y0 = y - r;
            if (y0 < 0) {
                y0 = 0;
            }
            int x1 = x + r;
            if (x1 >= width) {
                x1 = width - 1;
            }
            int y1 = y + r;
            if (y1 >= height) {
                y1 = height - 1;
            }
            int count = (x1 - x0 + 1) * (y1 - y0 + 1);
            long long total = square_sum(prefix, stride, x0, y0, x1, y1);
            int average = (int)(total / count);
            int old = image->pixels[y * width + x];
            int delta = old - average;
            int adjust = 0;
            if (delta >= 0) {
                adjust = (delta * amount) / 100;
            } else {
                adjust = -(((-delta) * amount) / 100);
            }
            int value = old + adjust;
            if (value < 0) {
                value = 0;
            } else if (value > 255) {
                value = 255;
            }
            if (value != old) {
                changed += 1;
            }
            enhanced[y * width + x] = value;
            total_sum += value;
        }
    }
    if (amount > 0 && !push_snapshot(image)) {
        free(prefix);
        free(enhanced);
        printf("ERR HISTORY\n");
        return;
    }
    free(prefix);
    free(image->pixels);
    image->pixels = enhanced;
    printf("OK %s %d %lld\n", ident, changed, total_sum);
}
