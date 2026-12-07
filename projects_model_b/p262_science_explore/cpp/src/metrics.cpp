#include "common.hpp"

namespace engine {

i64 Metrics::stabilityScore(const Session& session) {
    i64 penalty = DomainRules::spreadOf(session) * 60;
    if (penalty > kCalibrationHigh) {
        penalty = kCalibrationHigh;
    }
    return kCalibrationHigh - penalty;
}

i64 Metrics::activityScore(const Session& session) {
    i64 raw = static_cast<i64>(session.trials.size()) * 700 +
              DomainRules::densityBonus(session.trials.size());
    if (raw > kCalibrationHigh) {
        raw = kCalibrationHigh;
    }
    return raw;
}

i64 Metrics::scoreSession(const Session& session) {
    const i64 total = session.calibration + stabilityScore(session) +
                      activityScore(session);
    return total / 3;
}

std::string Metrics::classOf(const Session& session) {
    return DomainRules::classOf(session, scoreSession(session));
}

i64 Metrics::percentileIndex(i64 count, i64 percent) {
    if (count <= 0) {
        return 0;
    }
    return ((count - 1) * percent) / 100;
}

ScoreStats Metrics::rollup(const Registry& registry) {
    std::vector<i64> scores;
    for (const Session& session : registry.sessions()) {
        scores.push_back(scoreSession(session));
    }
    std::vector<i64> ordered = scores;
    std::sort(ordered.begin(), ordered.end());
    ScoreStats stats;
    stats.sessions = static_cast<i64>(ordered.size());
    stats.trials = registry.totalTrials();
    stats.outliers = registry.totalOutliers();
    if (!scores.empty()) {
        i64 total = 0;
        for (i64 value : scores) {
            total += value;
        }
        stats.mean = total / stats.sessions;
        stats.median = ordered[(ordered.size() - 1) / 2];
        stats.p90 = ordered[static_cast<std::size_t>(percentileIndex(stats.sessions, 90))];
    }
    return stats;
}

std::string Metrics::formatScanRow(const Session& session) {
    return "S " + session.sid + " " + session.domain + " " +
           std::to_string(scoreSession(session)) + " " +
           std::to_string(DomainRules::medianOf(session)) + " " +
           std::to_string(session.trials.size());
}

std::string Metrics::formatRankRow(std::size_t position, const Session& session) {
    return "R " + std::to_string(position) + " " + session.sid + " " +
           std::to_string(scoreSession(session)) + " " +
           std::to_string(session.calibration);
}

std::vector<std::string> Metrics::formatStats(const Registry& registry) {
    const ScoreStats stats = rollup(registry);
    const std::map<std::string, i64> counts = registry.countsByDomain();
    return {
        "STATS sessions=" + std::to_string(stats.sessions) +
            " trials=" + std::to_string(stats.trials) +
            " mean=" + std::to_string(stats.mean) +
            " median=" + std::to_string(stats.median) +
            " p90=" + std::to_string(stats.p90) +
            " outliers=" + std::to_string(stats.outliers),
        "DOMAIN physics=" + std::to_string(counts.at("physics")) +
            " chemistry=" + std::to_string(counts.at("chemistry")) +
            " biology=" + std::to_string(counts.at("biology")),
    };
}

}  // namespace engine
