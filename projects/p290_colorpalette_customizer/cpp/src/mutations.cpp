#include "app.hpp"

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

static Color adjust_color(const Color &color, int sat_delta, int bright_delta, int contrast_delta) {
    int gray = (color.r + color.g + color.b) / 3;
    int sat_factor = 100 + sat_delta;
    int r = clamp_channel(gray + scale_signed(color.r - gray, sat_factor));
    int g = clamp_channel(gray + scale_signed(color.g - gray, sat_factor));
    int b = clamp_channel(gray + scale_signed(color.b - gray, sat_factor));
    int bright_factor = 100 + bright_delta;
    r = clamp_channel(scale_signed(r, bright_factor));
    g = clamp_channel(scale_signed(g, bright_factor));
    b = clamp_channel(scale_signed(b, bright_factor));
    int contrast_factor = 100 + contrast_delta;
    r = clamp_channel(128 + scale_signed(r - 128, contrast_factor));
    g = clamp_channel(128 + scale_signed(g - 128, contrast_factor));
    b = clamp_channel(128 + scale_signed(b - 128, contrast_factor));
    Color tuned;
    tuned.r = r;
    tuned.g = g;
    tuned.b = b;
    return tuned;
}

std::string palette_create(Store &store, const std::string &id, const std::string &name) {
    if (!valid_id(id) || !valid_name(name)) {
        return "ERR SYNTAX";
    }
    if (find_palette(store, id) != nullptr) {
        return "ERR EXISTS";
    }
    if (static_cast<int>(store.palettes.size()) >= MAX_PALETTES) {
        return "ERR CAPACITY";
    }
    history_record(store);
    create_palette(store, id, name);
    return "OK PAL " + id;
}

std::string swatch_add(Store &store, const std::string &id, const std::string &hex_text) {
    Palette *palette = find_palette(store, id);
    if (palette == nullptr) {
        return "ERR NOTFOUND";
    }
    int r = 0;
    int g = 0;
    int b = 0;
    if (!parse_hex(hex_text, r, g, b)) {
        return "ERR SYNTAX";
    }
    if (has_color(palette->colors, r, g, b)) {
        return "ERR DUP";
    }
    if (static_cast<int>(palette->colors.size()) >= MAX_COLORS) {
        return "ERR CAPACITY";
    }
    history_record(store);
    Color color;
    color.r = r;
    color.g = g;
    color.b = b;
    int index = append_color(*palette, color);
    return "OK ADD " + id + " " + std::to_string(index) + " " + format_hex(r, g, b);
}

std::string swatch_adjust(Store &store, const std::string &id, const std::string &index_text, const std::string &sat_text, const std::string &bright_text, const std::string &contrast_text) {
    Palette *palette = find_palette(store, id);
    if (palette == nullptr) {
        return "ERR NOTFOUND";
    }
    long index = 0;
    long sat = 0;
    long bright = 0;
    long contrast = 0;
    if (!parse_int(index_text, index) || !parse_int(sat_text, sat) || !parse_int(bright_text, bright) || !parse_int(contrast_text, contrast)) {
        return "ERR SYNTAX";
    }
    if (!in_range(index, 0, static_cast<long>(palette->colors.size()) - 1)) {
        return "ERR RANGE";
    }
    if (!in_range(sat, -100, 100)) {
        return "ERR RANGE";
    }
    if (!in_range(bright, -100, 100) || !in_range(contrast, -100, 100)) {
        return "ERR RANGE";
    }
    history_record(store);
    Color tuned = adjust_color(palette->colors[static_cast<std::size_t>(index)], static_cast<int>(sat), static_cast<int>(bright), static_cast<int>(contrast));
    palette->colors[static_cast<std::size_t>(index)] = tuned;
    return "OK ADJUST " + id + " " + std::to_string(index) + " " + format_hex(tuned.r, tuned.g, tuned.b);
}

std::string swatch_mix(Store &store, const std::string &id, const std::string &left_text, const std::string &right_text, const std::string &percent_text) {
    Palette *palette = find_palette(store, id);
    if (palette == nullptr) {
        return "ERR NOTFOUND";
    }
    long left = 0;
    long right = 0;
    long percent = 0;
    if (!parse_int(left_text, left) || !parse_int(right_text, right) || !parse_int(percent_text, percent)) {
        return "ERR SYNTAX";
    }
    if (!in_range(left, 0, static_cast<long>(palette->colors.size()) - 1)) {
        return "ERR RANGE";
    }
    if (!in_range(right, 0, static_cast<long>(palette->colors.size()) - 1)) {
        return "ERR RANGE";
    }
    if (!in_range(percent, 0, 100)) {
        return "ERR RANGE";
    }
    if (static_cast<int>(palette->colors.size()) >= MAX_COLORS) {
        return "ERR CAPACITY";
    }
    history_record(store);
    const Color &a = palette->colors[static_cast<std::size_t>(left)];
    const Color &b = palette->colors[static_cast<std::size_t>(right)];
    int r = static_cast<int>((a.r * (100 - percent) + b.r * percent) / 100);
    int g = static_cast<int>((a.g * (100 - percent) + b.g * percent) / 100);
    int blue = static_cast<int>((a.b * (100 - percent) + b.b * percent) / 100);
    Color color;
    color.r = r;
    color.g = g;
    color.b = blue;
    int index = append_color(*palette, color);
    return "OK MIX " + id + " " + std::to_string(index) + " " + format_hex(r, g, blue);
}
