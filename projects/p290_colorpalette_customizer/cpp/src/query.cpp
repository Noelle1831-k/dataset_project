#include "app.hpp"

int luminance(const Color &color) {
    return (299 * color.r + 587 * color.g + 114 * color.b) / 1000;
}

bool has_color(const std::vector<Color> &colors, int r, int g, int b) {
    for (std::size_t index = 0; index < colors.size(); index += 1) {
        const Color &color = colors[index];
        if (color.r == r && color.g == g && color.b == b) {
            return true;
        }
    }
    return false;
}

std::vector<int> filter_range(const Palette &palette, int low, int high) {
    std::vector<int> selected;
    if (low > high) {
        return selected;
    }
    int index = 0;
    while (index < static_cast<int>(palette.colors.size())) {
        int value = luminance(palette.colors[index]);
        if (value >= low && value <= high) {
            selected.push_back(index);
        }
        index += 1;
    }
    return selected;
}
