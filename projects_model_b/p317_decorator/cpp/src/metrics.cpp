#include "common.hpp"

namespace engine {

std::string density(i64 coverage) {
    if (coverage >= 10000) {
        return "SATURATED";
    }
    if (coverage >= 5000) {
        return "DENSE";
    }
    if (coverage >= 1000) {
        return "NORMAL";
    }
    if (coverage > 0) {
        return "SPARSE";
    }
    return "EMPTY";
}

i64 total_bps(const std::vector<Placement>& placements) {
    i64 total = 0;
    for (const Placement& placement : placements) {
        total += placement.area_bps();
    }
    return total;
}

i64 mean_bps(const std::vector<i64>& values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (const i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 median_bps(const std::vector<i64>& values) {
    if (values.empty()) {
        return 0;
    }
    std::vector<i64> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    const std::size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

std::size_t outliers(const std::vector<i64>& values, i64 mean) {
    std::size_t total = 0;
    for (const i64 value : values) {
        if (value > mean * 3) {
            total += 1;
        }
    }
    return total;
}

std::string render_motif(const Motif& motif) {
    return "MOTIF id=" + motif.ident + " kind=" + motif.kind +
           " w=" + std::to_string(motif.width) +
           " h=" + std::to_string(motif.height) +
           " ink=" + std::to_string(motif.ink) +
           " area=" + std::to_string(motif.area());
}

std::vector<std::string> report_lines(const Panel& panel, std::size_t top_k) {
    std::vector<i64> values;
    values.reserve(panel.placements.size());
    for (const Placement& placement : panel.placements) {
        values.push_back(placement.area_bps());
    }
    const i64 total = total_bps(panel.placements);
    const i64 coverage = total / panel.area();
    const i64 mean = mean_bps(values);
    const std::vector<Placement> ranked = top_placements(panel.placements, top_k);
    std::vector<std::string> lines;
    lines.push_back("OK REPORT panel=" + panel.name +
                    " w=" + std::to_string(panel.width) +
                    " h=" + std::to_string(panel.height) +
                    " placements=" + std::to_string(values.size()) +
                    " area_bps=" + std::to_string(total) +
                    " coverage_bps=" + std::to_string(coverage) +
                    " density=" + density(coverage) +
                    " mean_area_bps=" + std::to_string(mean) +
                    " median_area_bps=" + std::to_string(median_bps(values)) +
                    " outliers=" + std::to_string(outliers(values, mean)) +
                    " top_n=" + std::to_string(ranked.size()));
    for (std::size_t index = 0; index < ranked.size(); ++index) {
        const Placement& placement = ranked[index];
        const i64 area = placement.area_bps();
        const i64 share = total == 0 ? 0 : (area * 10000) / total;
        lines.push_back("TOP rank=" + std::to_string(index + 1) +
                        " slot=" + std::to_string(placement.slot) +
                        " motif=" + placement.motif +
                        " area_bps=" + std::to_string(area) +
                        " share_bps=" + std::to_string(share));
    }
    return lines;
}

}  // namespace engine
