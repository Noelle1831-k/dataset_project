#include "app.hpp"

std::vector<int> ranked_indices(const Palette &palette, int low, int high) {
    std::vector<int> selected = filter_range(palette, low, high);
    std::sort(selected.begin(), selected.end(), [&palette](int left, int right) {
        int left_lum = luminance(palette.colors[static_cast<std::size_t>(left)]);
        int right_lum = luminance(palette.colors[static_cast<std::size_t>(right)]);
        if (left_lum != right_lum) {
            return left_lum > right_lum;
        }
        return left < right;
    });
    return selected;
}

std::string rank_text(const Palette &palette, int requested, int low, int high) {
    std::vector<int> selected = ranked_indices(palette, low, high);
    if (selected.empty() || requested == 0) {
        return "RANK NONE";
    }
    int limit = std::min(requested, static_cast<int>(selected.size()));
    std::string output;
    int place = 0;
    while (place < limit) {
        int index = selected[static_cast<std::size_t>(place)];
        const Color &color = palette.colors[static_cast<std::size_t>(index)];
        if (place > 0) {
            output += "\n";
        }
        output += "RANK " + std::to_string(place + 1) + " " + std::to_string(index) + " " + format_hex(color.r, color.g, color.b) + " " + std::to_string(luminance(color));
        place += 1;
    }
    return output;
}
