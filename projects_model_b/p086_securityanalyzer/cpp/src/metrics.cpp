#include "common.hpp"

namespace engine {

Stats summarise(const vector<i64> &values) {
    Stats stats;
    if (values.empty()) {
        return stats;
    }
    vector<i64> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    std::size_t size = ordered.size();
    i64 total = 0;
    for (std::size_t i = 0; i < size; ++i) {
        total += ordered[i];
    }
    std::size_t index = (9 * size) / 10;
    if (index > size - 1) {
        index = size - 1;
    }
    stats.count = static_cast<i64>(size);
    stats.mean = total / static_cast<i64>(size);
    stats.median = ordered[(size - 1) / 2];
    stats.p90 = ordered[index];
    stats.spread = ordered[size - 1] - ordered[0];
    stats.outliers = 0;
    i64 limit = 2 * stats.mean;
    for (std::size_t i = 0; i < size; ++i) {
        if (ordered[i] > limit) {
            ++stats.outliers;
        }
    }
    return stats;
}

string format_asset(const Asset &asset) {
    return "ASSET id=" + asset.id + " host=" + asset.host + " crit=" + std::to_string(asset.crit) +
           " open=" + std::to_string(asset.open_rows().size()) +
           " closed=" + std::to_string(asset.closed_count()) +
           " risk=" + std::to_string(asset.risk()) +
           " posture=" + std::to_string(asset.posture()) +
           " top=" + asset.top_severity();
}

string format_finding(const Finding &finding) {
    return "FINDING asset=" + finding.asset_id + " cve=" + finding.cve + " sev=" + finding.sev +
           " cvss=" + std::to_string(finding.cvss) + " status=" + (finding.open ? "open" : "closed") +
           " risk=" + std::to_string(finding.risk());
}

string format_stats(const Stats &stats) {
    return "METRICS mean=" + std::to_string(stats.mean) +
           " median=" + std::to_string(stats.median) +
           " p90=" + std::to_string(stats.p90) +
           " spread=" + std::to_string(stats.spread) +
           " outliers=" + std::to_string(stats.outliers);
}

}  // namespace engine
