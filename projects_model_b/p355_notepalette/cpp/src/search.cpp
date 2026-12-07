#include "common.hpp"

namespace engine {
using namespace std;

vector<Color> sort_colors(const vector<Color>& colors) {
    vector<Color> ordered = colors;
    sort(ordered.begin(), ordered.end(), [](const Color& left, const Color& right) {
        if (left.hue != right.hue) return left.hue < right.hue;
        if (left.lum != right.lum) return left.lum > right.lum;
        if (left.hex != right.hex) return left.hex < right.hex;
        return left.note < right.note;
    });
    return ordered;
}

i64 stat_value(const Palette& palette, const string& sort_key) {
    const Stats stats = palette_stats(palette);
    if (sort_key == "count") return stats.count;
    if (sort_key == "contrast") return stats.contrast;
    return stats.balance;
}

pair<i64, vector<FilterRow>> filter_palettes(
    Registry& registry, const string& category, const string& sort_key, i64 limit) {
    vector<Palette*> candidates;
    for (Palette* palette : registry.values()) {
        if (category == "all" || palette->category == category) candidates.push_back(palette);
    }
    if (sort_key == "name") {
        sort(candidates.begin(), candidates.end(), [](const Palette* left, const Palette* right) {
            if (left->name != right->name) return left->name < right->name;
            return left->pid < right->pid;
        });
    } else {
        sort(candidates.begin(), candidates.end(), [&sort_key](const Palette* left,
                                                              const Palette* right) {
            const i64 left_value = stat_value(*left, sort_key);
            const i64 right_value = stat_value(*right, sort_key);
            if (left_value != right_value) return left_value > right_value;
            return left->pid < right->pid;
        });
    }
    vector<FilterRow> rows;
    for (size_t i = 0; i < candidates.size() && static_cast<i64>(i) < limit; ++i) {
        rows.push_back(FilterRow{candidates[i], palette_stats(*candidates[i])});
    }
    return {static_cast<i64>(candidates.size()), rows};
}

pair<i64, vector<RankRow>> rank_palettes(
    Registry& registry, const string& metric, i64 limit) {
    vector<Palette*> ordered = registry.values();
    auto value_of = [&metric](const Palette* palette) -> i64 {
        if (metric == "count") return static_cast<i64>(palette->colors.size());
        const Stats stats = palette_stats(*palette);
        return metric == "contrast" ? stats.contrast : stats.balance;
    };
    sort(ordered.begin(), ordered.end(), [&value_of](const Palette* left, const Palette* right) {
        const i64 left_value = value_of(left);
        const i64 right_value = value_of(right);
        if (left_value != right_value) return left_value > right_value;
        return left->pid < right->pid;
    });
    vector<RankRow> rows;
    for (size_t i = 0; i < ordered.size() && static_cast<i64>(i) < limit; ++i) {
        rows.push_back(RankRow{ordered[i], value_of(ordered[i])});
    }
    return {static_cast<i64>(ordered.size()), rows};
}
}
