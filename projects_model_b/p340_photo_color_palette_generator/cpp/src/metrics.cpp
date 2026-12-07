#include "common.hpp"

namespace engine {

Stats photo_stats(const Photo &photo) {
    if (photo.colors.empty()) {
        return Stats{0, 0, 0, 0, 0, 0, "none"};
    }
    std::vector<int> values;
    for (const auto &entry : photo.colors) {
        values.push_back(static_cast<int>(luminance(entry.first)));
    }
    std::sort(values.begin(), values.end());
    std::size_t count = values.size();
    i64 sum = 0;
    for (int value : values) sum += value;
    i64 mean = sum / static_cast<i64>(count);
    i64 median;
    if (count % 2 == 1) median = values[count / 2];
    else median = (values[count / 2 - 1] + values[count / 2]) / 2;
    std::pair<i64, std::string> best{-1, ""};
    for (const auto &entry : photo.colors) {
        if (entry.second > best.first ||
            (entry.second == best.first && entry.first < best.second)) {
            best = {entry.second, entry.first};
        }
    }
    return Stats{static_cast<i64>(count), photo.total, mean, median,
                 values.front(), values.back(), "#" + best.second};
}

std::vector<std::string> render_palette(const Photo &photo,
                                        const std::vector<ColorRow> &rows,
                                        const std::string &mode) {
    std::vector<std::string> lines;
    lines.push_back("PALETTE id=" + photo.id + " mode=" + mode +
                    " size=" + std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const ColorRow &row = rows[i];
        std::string output = mode == "dominant" ? row.hex : complement(row.hex);
        std::string role = mode == "dominant" ? "dominant" : "complement";
        lines.push_back("PALETTE id=" + photo.id + " rank=" + std::to_string(i + 1) +
                        " src=#" + row.hex + " out=#" + output +
                        " count=" + std::to_string(row.count) +
                        " hue=" + std::to_string(hue(row.hex)) +
                        " lum=" + std::to_string(luminance(row.hex)) +
                        " role=" + role);
    }
    return lines;
}

std::vector<std::string> render_filter(const Photo &photo, std::size_t matched,
                                       const std::vector<ColorRow> &rows,
                                       const std::string &order) {
    std::vector<std::string> lines;
    lines.push_back("FILTER id=" + photo.id + " sort=" + order +
                    " matched=" + std::to_string(matched) +
                    " shown=" + std::to_string(rows.size()));
    for (const ColorRow &row : rows) {
        lines.push_back("COLOR id=" + photo.id + " hex=#" + row.hex +
                        " count=" + std::to_string(row.count) +
                        " hue=" + std::to_string(row.hue) +
                        " lum=" + std::to_string(row.lum));
    }
    return lines;
}

std::vector<std::string> render_inspect(const Photo &photo) {
    Stats stats = photo_stats(photo);
    return {"INSPECT id=" + photo.id + " name=" + photo.name +
            " unique=" + std::to_string(stats.unique) +
            " total=" + std::to_string(stats.total) +
            " mean_lum=" + std::to_string(stats.mean) +
            " median_lum=" + std::to_string(stats.median) +
            " min_lum=" + std::to_string(stats.low) +
            " max_lum=" + std::to_string(stats.high) +
            " dominant=" + stats.dominant};
}

std::vector<std::string> render_leaderboard(const std::vector<RankRow> &rows) {
    std::vector<std::string> lines;
    lines.push_back("LEADERBOARD count=" + std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const RankRow &row = rows[i];
        lines.push_back("RANK pos=" + std::to_string(i + 1) + " id=" + row.id +
                        " name=" + row.name + " unique=" + std::to_string(row.unique) +
                        " total=" + std::to_string(row.total) +
                        " score=" + std::to_string(row.score));
    }
    return lines;
}

} // namespace engine
