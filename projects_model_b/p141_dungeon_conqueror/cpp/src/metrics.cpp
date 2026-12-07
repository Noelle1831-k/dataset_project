#include "common.hpp"

namespace engine {

std::vector<i64> scoreValues(const std::vector<Hero *> &heroes) {
    std::vector<i64> vals;
    for (size_t i = 0; i < heroes.size(); ++i) {
        vals.push_back(heroes[i]->score);
    }
    return vals;
}

i64 meanOf(const std::vector<i64> &vals) {
    if (vals.empty()) {
        return 0;
    }
    i64 total = 0;
    for (size_t i = 0; i < vals.size(); ++i) {
        total += vals[i];
    }
    return total / static_cast<i64>(vals.size());
}

i64 medianOf(const std::vector<i64> &vals) {
    if (vals.empty()) {
        return 0;
    }
    std::vector<i64> ordered = vals;
    std::sort(ordered.begin(), ordered.end());
    i64 index = (static_cast<i64>(ordered.size()) - 1) / 2;
    return ordered[static_cast<size_t>(index)];
}

i64 p90Of(const std::vector<i64> &vals) {
    if (vals.empty()) {
        return 0;
    }
    std::vector<i64> ordered = vals;
    std::sort(ordered.begin(), ordered.end());
    i64 size = static_cast<i64>(ordered.size());
    i64 rank = (9 * size + 9) / 10;
    if (rank < 1) {
        rank = 1;
    }
    if (rank > size) {
        rank = size;
    }
    return ordered[static_cast<size_t>(rank - 1)];
}

i64 outlierCount(const std::vector<i64> &vals) {
    if (vals.empty()) {
        return 0;
    }
    i64 threshold = meanOf(vals) * 2;
    i64 count = 0;
    for (size_t i = 0; i < vals.size(); ++i) {
        if (vals[i] > threshold) {
            count += 1;
        }
    }
    return count;
}

Outcome renderState(Registry &registry, i64 seq) {
    Outcome out;
    out.lines.push_back("OK REPORT mode=state heroes=" + num(registry.count())
                        + " depth_max=" + num(registry.depth) + " seq=" + num(seq));
    std::vector<Hero *> rows = registry.all();
    for (size_t i = 0; i < rows.size(); ++i) {
        out.lines.push_back(heroLine(*rows[i]));
    }
    return out;
}

Outcome renderCount(Registry &registry, i64 seq) {
    Outcome out;
    out.lines.push_back("OK REPORT mode=count heroes=" + num(registry.count())
                        + " total_gold=" + num(registry.totalGold())
                        + " depth_max=" + num(registry.depth) + " seq=" + num(seq));
    return out;
}

Outcome renderStats(Registry &registry) {
    std::vector<Hero *> rows = registry.all();
    std::vector<i64> vals = scoreValues(rows);
    i64 peak = 0;
    if (!vals.empty()) {
        peak = *std::max_element(vals.begin(), vals.end());
    }
    Outcome out;
    out.lines.push_back("OK REPORT mode=stats n=" + num(static_cast<i64>(vals.size()))
                        + " mean=" + num(meanOf(vals)) + " median=" + num(medianOf(vals))
                        + " p90=" + num(p90Of(vals)) + " max=" + num(peak)
                        + " outliers=" + num(outlierCount(vals)));
    return out;
}

}  // namespace engine
