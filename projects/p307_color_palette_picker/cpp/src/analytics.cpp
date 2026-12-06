#include "app.hpp"

bool is_scheme(const std::string &scheme)
{
    return scheme == "comp" || scheme == "analog" || scheme == "triad";
}

int luminance(const Color &color)
{
    return trunc_div(299 * color.r + 587 * color.g + 114 * color.b, 1000);
}

void rgb_to_hsv(const Color &color, int &hue, int &sat, int &val)
{
    int mx = color.r;
    if (color.g > mx) {
        mx = color.g;
    }
    if (color.b > mx) {
        mx = color.b;
    }
    int mn = color.r;
    if (color.g < mn) {
        mn = color.g;
    }
    if (color.b < mn) {
        mn = color.b;
    }
    int delta = mx - mn;
    int h = 0;
    if (delta == 0) {
        h = 0;
    } else if (mx == color.r) {
        h = trunc_div(60 * (color.g - color.b), delta);
    } else if (mx == color.g) {
        h = 120 + trunc_div(60 * (color.b - color.r), delta);
    } else {
        h = 240 + trunc_div(60 * (color.r - color.g), delta);
    }
    while (h < 0) {
        h += 360;
    }
    h = h % 360;
    hue = h;
    sat = mx == 0 ? 0 : trunc_div(delta * 100, mx);
    val = mx;
}

Color hsv_to_rgb(int hue, int sat, int val)
{
    Color color;
    int h = hue % 360;
    while (h < 0) {
        h += 360;
    }
    if (sat <= 0) {
        color.r = val;
        color.g = val;
        color.b = val;
        return color;
    }
    int saturation = sat > 100 ? 100 : sat;
    int mx = val;
    int mn = trunc_div(mx * (100 - saturation), 100);
    int delta = mx - mn;
    int sector = h / 60;
    int frac = h % 60;
    int rise = trunc_div(delta * frac, 60);
    int fall = trunc_div(delta * (60 - frac), 60);
    if (sector == 0) {
        color.r = mx;
        color.g = mn + rise;
        color.b = mn;
    } else if (sector == 1) {
        color.r = mn + fall;
        color.g = mx;
        color.b = mn;
    } else if (sector == 2) {
        color.r = mn;
        color.g = mx;
        color.b = mn + rise;
    } else if (sector == 3) {
        color.r = mn;
        color.g = mn + fall;
        color.b = mx;
    } else if (sector == 4) {
        color.r = mn + rise;
        color.g = mn;
        color.b = mx;
    } else {
        color.r = mx;
        color.g = mn;
        color.b = mn + fall;
    }
    return color;
}

std::vector<Color> harmony_colors(const std::string &scheme, const Color &base)
{
    std::vector<Color> colors;
    int hue = 0;
    int sat = 0;
    int val = 0;
    rgb_to_hsv(base, hue, sat, val);
    if (scheme == "comp") {
        int partner = (hue + 180) % 360;
        int shade = trunc_div(val * 70, 100);
        colors.push_back(hsv_to_rgb(hue, sat, val));
        colors.push_back(hsv_to_rgb(partner, sat, val));
        colors.push_back(hsv_to_rgb(partner, sat, shade));
        return colors;
    }
    if (scheme == "analog") {
        colors.push_back(hsv_to_rgb(hue - 30, sat, val));
        colors.push_back(hsv_to_rgb(hue, sat, val));
        colors.push_back(hsv_to_rgb(hue + 30, sat, val));
        return colors;
    }
    colors.push_back(hsv_to_rgb(hue, sat, val));
    colors.push_back(hsv_to_rgb(hue + 120, sat, val));
    colors.push_back(hsv_to_rgb(hue + 240, sat, val));
    return colors;
}

int median_of(std::vector<int> values)
{
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    int size = static_cast<int>(values.size());
    int mid = size / 2;
    if (size % 2 == 1) {
        return values[mid];
    }
    return trunc_div(values[mid - 1] + values[mid], 2);
}

std::string stats_line(const Store &store)
{
    std::vector<int> lums;
    int total = 0;
    std::vector<const Photo *> rows = store.all_photos();
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        for (std::size_t j = 0; j < rows[i]->colors.size(); j += 1) {
            int value = luminance(rows[i]->colors[j]);
            lums.push_back(value);
            total += value;
        }
    }
    int colors = static_cast<int>(lums.size());
    int mean = colors == 0 ? 0 : trunc_div(total, colors);
    int median = median_of(lums);
    std::string text = "STATS photos=" + std::to_string(store.photo_count());
    text += " colors=" + std::to_string(colors);
    text += " palettes=" + std::to_string(store.palette_count());
    text += " mean_lum=" + std::to_string(mean);
    text += " median_lum=" + std::to_string(median);
    return text;
}

std::vector<std::string> harmony_lines(const std::string &scheme, const std::vector<Color> &colors)
{
    std::vector<std::string> lines;
    lines.push_back("HARMONY " + scheme + " " + std::to_string(static_cast<int>(colors.size())));
    for (std::size_t i = 0; i < colors.size(); i += 1) {
        lines.push_back(format_hex(colors[i]));
    }
    return lines;
}
