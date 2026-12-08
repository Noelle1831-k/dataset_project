#include "common.hpp"

namespace engine {

i64 mean_value(const std::vector<i64> &values) {
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    if (values.empty()) {
        return 0;
    }
    return total / static_cast<i64>(values.size());
}

i64 median_value(const std::vector<i64> &values) {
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

i64 percentile90(const std::vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    std::vector<i64> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    i64 index = (static_cast<i64>(ordered.size()) * 9 + 9) / 10 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= static_cast<i64>(ordered.size())) {
        index = static_cast<i64>(ordered.size()) - 1;
    }
    return ordered[static_cast<std::size_t>(index)];
}

std::vector<std::string> report_lines(const Registry &registry) {
    const std::map<std::string, i64> counts = registry.status_counts();
    const std::vector<i64> scores = registry.all_scores();
    std::ostringstream header;
    header << "REPORT total=" << registry.size()
           << " open=" << counts.at(STATUS_OPEN)
           << " triaged=" << counts.at(STATUS_TRIAGED)
           << " resolved=" << counts.at(STATUS_RESOLVED)
           << " suppressed=" << counts.at(STATUS_SUPPRESSED)
           << " alerts=" << registry.alert_count();
    std::ostringstream stats;
    stats << "SCORE mean=" << mean_value(scores)
          << " median=" << median_value(scores)
          << " p90=" << percentile90(scores)
          << " min=" << (scores.empty() ? 0 : *std::min_element(scores.begin(), scores.end()))
          << " max=" << (scores.empty() ? 0 : *std::max_element(scores.begin(), scores.end()));
    return {header.str(), stats.str()};
}

std::string finding_row(const Finding &finding) {
    std::ostringstream row;
    row << "ROW id=" << finding.ident << " asset=" << finding.asset
        << " category=" << finding.category << " severity=" << finding.severity
        << " confidence=" << finding.confidence << " score=" << finding.score
        << " status=" << finding.status << " alert=" << finding.alert;
    return row.str();
}

}  // namespace engine
