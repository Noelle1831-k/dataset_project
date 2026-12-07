#include "app.h"

int luma(int red, int green, int blue) {
    return (red * 299 + green * 587 + blue * 114) / 1000;
}

int mean_luma(const Image *image) {
    long long total = 0;
    for (int idx = 0; idx < image->count; idx += 1) {
        int base = idx * CHANNELS;
        total += luma(image->pixels[base], image->pixels[base + 1], image->pixels[base + 2]);
    }
    return (int)(total / image->count);
}

void channel_means(const Image *image, int *mean_red, int *mean_green, int *mean_blue) {
    long long sum_red = 0;
    long long sum_green = 0;
    long long sum_blue = 0;
    for (int idx = 0; idx < image->count; idx += 1) {
        int base = idx * CHANNELS;
        sum_red += image->pixels[base];
        sum_green += image->pixels[base + 1];
        sum_blue += image->pixels[base + 2];
    }
    *mean_red = (int)(sum_red / image->count);
    *mean_green = (int)(sum_green / image->count);
    *mean_blue = (int)(sum_blue / image->count);
}

void lum_extremes(const Image *image, int *low, int *high) {
    int floor_value = 256;
    int ceiling_value = -1;
    for (int idx = 0; idx < image->count; idx += 1) {
        int base = idx * CHANNELS;
        int tone = luma(image->pixels[base], image->pixels[base + 1], image->pixels[base + 2]);
        if (tone < floor_value) {
            floor_value = tone;
        }
        if (tone > ceiling_value) {
            ceiling_value = tone;
        }
    }
    *low = floor_value;
    *high = ceiling_value;
}

int checksum(const Image *image) {
    long long acc = 0;
    int total = image->count * CHANNELS;
    for (int idx = 0; idx < total; idx += 1) {
        acc = (acc + (long long)(idx + 1) * image->pixels[idx]) % CHECKSUM_MOD;
    }
    return (int)acc;
}

void preview_line(const Image *image, char *out) {
    int mean_red = 0;
    int mean_green = 0;
    int mean_blue = 0;
    int low = 0;
    int high = 0;
    channel_means(image, &mean_red, &mean_green, &mean_blue);
    lum_extremes(image, &low, &high);
    snprintf(out, MAX_OUT, "OK PREVIEW %s %d %d %d %d %d %d %d %d %d", image->ident, image->width,
             image->height, mean_red, mean_green, mean_blue, mean_luma(image), low, high, checksum(image));
}
