#include "app.h"

int clamp8(int value) {
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return value;
}

int blend_channel(int channel, int target, int intensity) {
    int weighted = (100 - intensity) * channel;
    weighted += intensity * target;
    return clamp8(weighted / 100);
}

bool target_for(const char *name, int red, int green, int blue, int out[3]) {
    if (strcmp(name, "bw") == 0) {
        int tone = luma(red, green, blue);
        out[0] = tone;
        out[1] = tone;
        out[2] = tone;
        return true;
    }
    if (strcmp(name, "sepia") == 0) {
        out[0] = (393 * red + 769 * green + 119 * blue) / 1000;
        out[1] = (196 * red + 687 * green + 169 * blue) / 1000;
        out[2] = (68 * red + 534 * green + 24 * blue) / 1000;
        return true;
    }
    if (strcmp(name, "vintage") == 0) {
        out[0] = (85 * red + 15 * green) / 100 + 30;
        out[1] = (10 * red + 90 * green) / 100 + 10;
        out[2] = (20 * green + 80 * blue) / 100 + 25;
        return true;
    }
    if (strcmp(name, "invert") == 0) {
        out[0] = 255 - red;
        out[1] = 255 - green;
        out[2] = 255 - blue;
        return true;
    }
    if (strcmp(name, "artistic") == 0) {
        out[0] = (blue / 64) * 64 + 32;
        out[1] = (red / 64) * 64 + 16;
        out[2] = (green / 64) * 64;
        return true;
    }
    return false;
}

void apply_filter(Store *store, int index, const char *name, int intensity, char *out) {
    Image *image = &store->items[index];
    int targets[3] = {0, 0, 0};
    if (!push_snapshot(store, index)) {
        snprintf(out, MAX_OUT, "ERR HISTORY_FULL");
        return;
    }
    for (int idx = 0; idx < image->count; idx += 1) {
        int base = idx * CHANNELS;
        int red = image->pixels[base];
        int green = image->pixels[base + 1];
        int blue = image->pixels[base + 2];
        if (!target_for(name, red, green, blue, targets)) {
            snprintf(out, MAX_OUT, "ERR BAD_FILTER");
            return;
        }
        image->pixels[base] = blend_channel(red, targets[0], intensity);
        image->pixels[base + 1] = blend_channel(green, targets[1], intensity);
        image->pixels[base + 2] = blend_channel(blue, targets[2], intensity);
    }
    strncpy(image->last_filter, name, sizeof(image->last_filter) - 1);
    image->last_filter[sizeof(image->last_filter) - 1] = '\0';
    image->applied += 1;
    int tone = mean_luma(image);
    snprintf(out, MAX_OUT, "OK FILTER %s %s %d %d", image->ident, name, intensity, tone);
}
