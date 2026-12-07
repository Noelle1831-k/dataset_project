#include "common.hpp"

namespace engine {

namespace {

bool hex_less(const std::string &left, const std::string &right) {
    return left < right;
}

} // namespace

std::vector<ColorRow> top_colors(const Photo &photo, std::size_t limit) {
    std::vector<ColorRow> rows;
    for (const auto &entry : photo.colors) {
        rows.push_back(ColorRow{entry.first, entry.second, 0, 0});
    }
    std::sort(rows.begin(), rows.end(), [](const ColorRow &left, const ColorRow &right) {
        if (left.count != right.count) return left.count > right.count;
        return hex_less(left.hex, right.hex);
    });
    if (rows.size() > limit) rows.resize(limit);
    return rows;
}

FilterResult filter_colors(const Photo &photo, int low, int high,
                           const std::string &order, std::size_t limit) {
    std::vector<ColorRow> rows;
    for (const auto &entry : photo.colors) {
        int value = static_cast<int>(luminance(entry.first));
        if (value < low || value > high) continue;
        rows.push_back(ColorRow{entry.first, entry.second, value, hue(entry.first)});
    }
    std::size_t matched = rows.size();
    if (order == "count") {
        std::sort(rows.begin(), rows.end(), [](const ColorRow &left, const ColorRow &right) {
            if (left.count != right.count) return left.count > right.count;
            return hex_less(left.hex, right.hex);
        });
    } else if (order == "lum") {
        std::sort(rows.begin(), rows.end(), [](const ColorRow &left, const ColorRow &right) {
            if (left.lum != right.lum) return left.lum < right.lum;
            if (left.hue != right.hue) return left.hue < right.hue;
            return hex_less(left.hex, right.hex);
        });
    } else if (order == "hue") {
        std::sort(rows.begin(), rows.end(), [](const ColorRow &left, const ColorRow &right) {
            if (left.hue != right.hue) return left.hue < right.hue;
            if (left.lum != right.lum) return left.lum < right.lum;
            return hex_less(left.hex, right.hex);
        });
    } else {
        std::sort(rows.begin(), rows.end(), [](const ColorRow &left, const ColorRow &right) {
            return hex_less(left.hex, right.hex);
        });
    }
    if (rows.size() > limit) rows.resize(limit);
    return FilterResult{matched, rows};
}

std::vector<RankRow> leaderboard(const Registry &registry, std::size_t limit) {
    std::vector<RankRow> rows;
    for (const Photo *photo : registry.active()) {
        i64 score = static_cast<i64>(photo->colors.size()) * 1000 +
                    std::min<i64>(photo->total, 999999);
        rows.push_back(RankRow{photo->id, photo->name,
                               static_cast<i64>(photo->colors.size()), photo->total, score});
    }
    std::sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.unique != right.unique) return left.unique > right.unique;
        if (left.total != right.total) return left.total > right.total;
        return left.id < right.id;
    });
    if (rows.size() > limit) rows.resize(limit);
    return rows;
}

} // namespace engine
