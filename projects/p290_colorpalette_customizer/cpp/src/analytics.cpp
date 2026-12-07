#include "app.hpp"

std::string stats_text(const Palette &palette) {
    const std::vector<Color> &colors = palette.colors;
    if (colors.empty()) {
        return "STATS 0 0 0 0 0 0 -1 NONE";
    }
    long total_r = 0;
    long total_g = 0;
    long total_b = 0;
    long total_lum = 0;
    int unique = 0;
    for (std::size_t index = 0; index < colors.size(); index += 1) {
        const Color &color = colors[index];
        total_r += color.r;
        total_g += color.g;
        total_b += color.b;
        total_lum += luminance(color);
        bool duplicate = false;
        for (std::size_t prior = 0; prior < index; prior += 1) {
            const Color &other = colors[prior];
            if (color.r == other.r && color.g == other.g && color.b == other.b) {
                duplicate = true;
                break;
            }
        }
        if (!duplicate) {
            unique += 1;
        }
    }
    long count = static_cast<long>(colors.size());
    std::vector<int> ordered = ranked_indices(palette, 0, 255);
    int best_index = ordered.empty() ? -1 : ordered[0];
    std::string best_hex = "NONE";
    if (best_index >= 0) {
        const Color &best = colors[static_cast<std::size_t>(best_index)];
        best_hex = format_hex(best.r, best.g, best.b);
    }
    return "STATS " + std::to_string(count) + " " + std::to_string(total_r / count) + " " + std::to_string(total_g / count) + " " + std::to_string(total_b / count) + " " + std::to_string(total_lum / count) + " " + std::to_string(unique) + " " + std::to_string(best_index) + " " + best_hex;
}
