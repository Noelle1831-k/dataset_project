#include "common.h"

const char *const DOM_CATEGORIES[5] = {"warm", "cool", "pastel", "neutral", "vivid"};
const char *const DOM_LAYOUTS[3] = {"grid", "row", "mosaic"};
const char *const DOM_ROLES[3] = {"base", "accent", "neutral"};

static int64_t hex_pair(const char *text) {
    char digits[3] = {text[0], text[1], '\0'};
    return (int64_t)strtol(digits, NULL, 16);
}

static int64_t max3(int64_t a, int64_t b, int64_t c) {
    int64_t value = a > b ? a : b;
    return value > c ? value : c;
}

static int64_t min3(int64_t a, int64_t b, int64_t c) {
    int64_t value = a < b ? a : b;
    return value < c ? value : c;
}

void dom_make_color(const char *hex, const char *role, const char *note, Color *out) {
    int64_t r = hex_pair(hex);
    int64_t g = hex_pair(hex + 2);
    int64_t b = hex_pair(hex + 4);
    int64_t mx = max3(r, g, b);
    int64_t mn = min3(r, g, b);
    int64_t delta = mx - mn;
    int64_t hue = 0;
    if (delta != 0) {
        if (mx == r) {
            int64_t numerator = g - b;
            if (numerator < 0) numerator += 6 * delta;
            hue = (60 * numerator) / delta;
        } else if (mx == g) {
            hue = (60 * (2 * delta + b - r)) / delta;
        } else {
            hue = (60 * (4 * delta + r - g)) / delta;
        }
        hue %= 360;
    }
    snprintf(out->hex, sizeof(out->hex), "%s", hex);
    snprintf(out->role, sizeof(out->role), "%s", role);
    snprintf(out->note, sizeof(out->note), "%s", note);
    out->hue = hue;
    out->sat = mx == 0 ? 0 : (delta * 10000) / mx;
    out->val = (mx * 10000) / 255;
    out->lum = (299 * r + 587 * g + 114 * b) / 1000;
}

void dom_make_palette(const char *pid, const char *name, const char *category,
                      const char *layout, Palette *out) {
    memset(out, 0, sizeof(*out));
    snprintf(out->pid, sizeof(out->pid), "%s", pid);
    snprintf(out->name, sizeof(out->name), "%s", name);
    snprintf(out->category, sizeof(out->category), "%s", category);
    snprintf(out->layout, sizeof(out->layout), "%s", layout);
    out->count = 0;
}

void dom_copy_colors(Color target[], const Color source[], int count) {
    for (int i = 0; i < count; i++) target[i] = source[i];
}
