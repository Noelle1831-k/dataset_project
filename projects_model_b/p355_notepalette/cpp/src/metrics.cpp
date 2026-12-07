#include "common.hpp"

namespace engine {
using namespace std;

Stats palette_stats(const Palette& palette) {
    Stats stats;
    stats.count = static_cast<i64>(palette.colors.size());
    if (stats.count == 0) return stats;
    i64 sat_total = 0;
    i64 val_total = 0;
    i64 min_lum = 255;
    i64 max_lum = 0;
    for (const Color& color : palette.colors) {
        sat_total += color.sat;
        val_total += color.val;
        min_lum = min(min_lum, color.lum);
        max_lum = max(max_lum, color.lum);
    }
    stats.mean_sat = sat_total / stats.count;
    stats.mean_val = val_total / stats.count;
    stats.contrast = (max_lum - min_lum) * 10000 / 255;
    const i64 drift = (stats.mean_sat > 5000 ? stats.mean_sat - 5000 : 5000 - stats.mean_sat) +
                      (stats.mean_val > 5000 ? stats.mean_val - 5000 : 5000 - stats.mean_val);
    stats.balance = max<i64>(0, 10000 - drift);
    return stats;
}

Lines render_detail(const Palette& palette, const Stats& stats, const vector<Color>& colors) {
    Lines lines;
    lines.push_back("REPORT pid=" + palette.pid + " name=" + palette.name +
        " category=" + palette.category + " layout=" + palette.layout +
        " colors=" + to_string(stats.count) + " mean_sat=" + to_string(stats.mean_sat) +
        " mean_val=" + to_string(stats.mean_val) + " contrast=" + to_string(stats.contrast) +
        " balance=" + to_string(stats.balance));
    for (size_t i = 0; i < colors.size(); ++i) {
        const Color& color = colors[i];
        lines.push_back("C " + to_string(i + 1) + " " + color.hex + " role=" + color.role +
            " hue=" + to_string(color.hue) + " sat=" + to_string(color.sat) +
            " val=" + to_string(color.val) + " lum=" + to_string(color.lum) +
            " note=" + color.note);
    }
    return lines;
}

Lines render_filter(const string& category, const string& sort_key,
                    i64 matched, const vector<FilterRow>& rows) {
    Lines lines;
    lines.push_back("FILTER category=" + category + " sort=" + sort_key +
        " matched=" + to_string(matched) + " shown=" + to_string(rows.size()));
    for (const FilterRow& row : rows) {
        lines.push_back("P " + row.palette->pid + " name=" + row.palette->name +
            " colors=" + to_string(row.stats.count) + " balance=" + to_string(row.stats.balance) +
            " contrast=" + to_string(row.stats.contrast));
    }
    return lines;
}

Lines render_rank(const string& metric, i64 total, const vector<RankRow>& rows) {
    Lines lines;
    lines.push_back("RANK metric=" + metric + " total=" + to_string(total) +
        " shown=" + to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); ++i) {
        const Palette& palette = *rows[i].palette;
        lines.push_back("R " + to_string(i + 1) + " " + palette.pid + " name=" + palette.name +
            " " + metric + "=" + to_string(rows[i].value) + " colors=" +
            to_string(palette.colors.size()));
    }
    return lines;
}
}
