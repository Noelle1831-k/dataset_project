#include "common.h"

void dom_init_photo(Photo *photo, const char *id, const char *name) {
    memset(photo, 0, sizeof(*photo));
    strcpy(photo->id, id);
    strcpy(photo->name, name);
    photo->active = true;
}

void dom_clone(Photo *dst, const Photo *src) {
    *dst = *src;
}

int dom_color_index(const Photo *photo, const char *code) {
    for (int i = 0; i < photo->ncolors; ++i) {
        if (strcmp(photo->colors[i].hex, code) == 0) return i;
    }
    return -1;
}

void dom_add_samples(Photo *photo, const char *code, int64_t amount) {
    int index = dom_color_index(photo, code);
    if (index < 0) {
        index = photo->ncolors;
        strcpy(photo->colors[index].hex, code);
        photo->colors[index].count = 0;
        photo->ncolors += 1;
    }
    photo->colors[index].count += amount;
    photo->total += amount;
}

int64_t dom_luminance(const char *code) {
    int r, g, b;
    if (lex_hex_rgb(code, &r, &g, &b) != ST_OK) return 0;
    return (299 * (int64_t)r + 587 * (int64_t)g + 114 * (int64_t)b) / 1000;
}

int dom_hue(const char *code) {
    int r, g, b, high, low, delta, result;
    if (lex_hex_rgb(code, &r, &g, &b) != ST_OK) return 0;
    high = r > g ? r : g;
    if (b > high) high = b;
    low = r < g ? r : g;
    if (b < low) low = b;
    delta = high - low;
    if (delta == 0) return 0;
    if (high == r) {
        int num = g - b;
        if (num < 0) num += 6 * delta;
        result = (int)(((int64_t)num * 60) / delta);
    } else if (high == g) {
        result = (int)(((int64_t)(b - r + 2 * delta) * 60) / delta);
    } else {
        result = (int)(((int64_t)(r - g + 4 * delta) * 60) / delta);
    }
    return result >= 360 ? 0 : result;
}

void dom_complement(const char *code, char out[7]) {
    static const char digits[] = "0123456789ABCDEF";
    int r, g, b;
    int values[3];
    lex_hex_rgb(code, &r, &g, &b);
    values[0] = 255 - r;
    values[1] = 255 - g;
    values[2] = 255 - b;
    for (int i = 0; i < 3; ++i) {
        out[i * 2] = digits[values[i] / 16];
        out[i * 2 + 1] = digits[values[i] % 16];
    }
    out[6] = '\0';
}

bool dom_valid_mode(const char *mode) {
    return strcmp(mode, "dominant") == 0 || strcmp(mode, "complementary") == 0;
}
