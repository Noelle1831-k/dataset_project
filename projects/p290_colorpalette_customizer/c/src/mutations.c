#include "app.h"

static int clamp_channel(int value) {
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return value;
}

static int scale_signed(int value, int factor) {
    if (value < 0) {
        return -(((-value) * factor) / 100);
    }
    return (value * factor) / 100;
}

static Color adjust_color(const Color *color, int sat_delta, int bright_delta, int contrast_delta) {
    int gray = (color->r + color->g + color->b) / 3;
    int sat_factor = 100 + sat_delta;
    int r = clamp_channel(gray + scale_signed(color->r - gray, sat_factor));
    int g = clamp_channel(gray + scale_signed(color->g - gray, sat_factor));
    int b = clamp_channel(gray + scale_signed(color->b - gray, sat_factor));
    int bright_factor = 100 + bright_delta;
    Color tuned;
    r = clamp_channel(scale_signed(r, bright_factor));
    g = clamp_channel(scale_signed(g, bright_factor));
    b = clamp_channel(scale_signed(b, bright_factor));
    int contrast_factor = 100 + contrast_delta;
    tuned.r = clamp_channel(128 + scale_signed(r - 128, contrast_factor));
    tuned.g = clamp_channel(128 + scale_signed(g - 128, contrast_factor));
    tuned.b = clamp_channel(128 + scale_signed(b - 128, contrast_factor));
    return tuned;
}

void palette_create(Store *store, const char *id, const char *name, char *out, size_t cap) {
    if (!valid_id(id) || !valid_name(name)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (find_palette(store, id) != NULL) {
        snprintf(out, cap, "ERR EXISTS");
        return;
    }
    if (palette_count(store) >= MAX_PALETTES) {
        snprintf(out, cap, "ERR CAPACITY");
        return;
    }
    history_record(store);
    create_palette(store, id, name);
    snprintf(out, cap, "OK PAL %s", id);
}

void swatch_add(Store *store, const char *id, const char *hex_text, char *out, size_t cap) {
    Palette *palette = find_palette(store, id);
    Color color;
    int index;
    int r;
    int g;
    int b;
    if (palette == NULL) {
        snprintf(out, cap, "ERR NOTFOUND");
        return;
    }
    if (!parse_hex(hex_text, &r, &g, &b)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (has_color(palette, r, g, b)) {
        snprintf(out, cap, "ERR DUP");
        return;
    }
    if (palette->count >= MAX_COLORS) {
        snprintf(out, cap, "ERR CAPACITY");
        return;
    }
    history_record(store);
    color.r = r;
    color.g = g;
    color.b = b;
    index = append_color(palette, color);
    snprintf(out, cap, "OK ADD %s %d #%02X%02X%02X", id, index, r, g, b);
}

void swatch_adjust(Store *store, const char *id, const char *index_text, const char *sat_text, const char *bright_text, const char *contrast_text, char *out, size_t cap) {
    Palette *palette = find_palette(store, id);
    long index;
    long sat;
    long bright;
    long contrast;
    Color tuned;
    if (palette == NULL) {
        snprintf(out, cap, "ERR NOTFOUND");
        return;
    }
    if (!parse_int(index_text, &index) || !parse_int(sat_text, &sat) || !parse_int(bright_text, &bright) || !parse_int(contrast_text, &contrast)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (!in_range(index, 0, (long)palette->count - 1)) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    if (!in_range(sat, -100, 100)) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    if (!in_range(bright, -100, 100) || !in_range(contrast, -100, 100)) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    history_record(store);
    tuned = adjust_color(&palette->colors[(size_t)index], (int)sat, (int)bright, (int)contrast);
    palette->colors[(size_t)index] = tuned;
    snprintf(out, cap, "OK ADJUST %s %ld #%02X%02X%02X", id, index, tuned.r, tuned.g, tuned.b);
}

void swatch_mix(Store *store, const char *id, const char *left_text, const char *right_text, const char *percent_text, char *out, size_t cap) {
    Palette *palette = find_palette(store, id);
    long left;
    long right;
    long percent;
    Color color;
    int index;
    if (palette == NULL) {
        snprintf(out, cap, "ERR NOTFOUND");
        return;
    }
    if (!parse_int(left_text, &left) || !parse_int(right_text, &right) || !parse_int(percent_text, &percent)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (!in_range(left, 0, (long)palette->count - 1)) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    if (!in_range(right, 0, (long)palette->count - 1)) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    if (!in_range(percent, 0, 100)) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    if (palette->count >= MAX_COLORS) {
        snprintf(out, cap, "ERR CAPACITY");
        return;
    }
    history_record(store);
    color.r = (int)((palette->colors[(size_t)left].r * (100 - percent) + palette->colors[(size_t)right].r * percent) / 100);
    color.g = (int)((palette->colors[(size_t)left].g * (100 - percent) + palette->colors[(size_t)right].g * percent) / 100);
    color.b = (int)((palette->colors[(size_t)left].b * (100 - percent) + palette->colors[(size_t)right].b * percent) / 100);
    index = append_color(palette, color);
    snprintf(out, cap, "OK MIX %s %d #%02X%02X%02X", id, index, color.r, color.g, color.b);
}
