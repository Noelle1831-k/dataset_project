#include "app.h"

int luminance(const Color *color) {
    return (299 * color->r + 587 * color->g + 114 * color->b) / 1000;
}

int has_color(const Palette *palette, int r, int g, int b) {
    int index = 0;
    while (index < palette->count) {
        const Color *color = &palette->colors[index];
        if (color->r == r && color->g == g && color->b == b) {
            return 1;
        }
        index += 1;
    }
    return 0;
}

int filter_range(const Palette *palette, int low, int high, int *indices, int max_indices) {
    int selected = 0;
    int index = 0;
    if (low > high) {
        return 0;
    }
    while (index < palette->count && selected < max_indices) {
        int value = luminance(&palette->colors[index]);
        if (value >= low && value <= high) {
            indices[selected] = index;
            selected += 1;
        }
        index += 1;
    }
    return selected;
}
