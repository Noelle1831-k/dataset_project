#include "common.hpp"

namespace engine {

bool Search::scanLess(const Session& left, const Session& right) {
    const i64 leftScore = Metrics::scoreSession(left);
    const i64 rightScore = Metrics::scoreSession(right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    const i64 leftMedian = DomainRules::medianOf(left);
    const i64 rightMedian = DomainRules::medianOf(right);
    if (leftMedian != rightMedian) {
        return leftMedian > rightMedian;
    }
    return left.sid < right.sid;
}

bool Search::rankLess(const Session& left, const Session& right) {
    const i64 leftScore = Metrics::scoreSession(left);
    const i64 rightScore = Metrics::scoreSession(right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    if (left.calibration != right.calibration) {
        return left.calibration > right.calibration;
    }
    return left.sid < right.sid;
}

std::vector<Session> Search::filterSessions(const Registry& registry,
                                            const std::string& domain, i64 low,
                                            i64 high) {
    std::vector<Session> rows;
    for (const Session& session : registry.sessions()) {
        if (session.domain != domain) {
            continue;
        }
        const i64 score = Metrics::scoreSession(session);
        if (score < low || score > high) {
            continue;
        }
        rows.push_back(session);
    }
    std::sort(rows.begin(), rows.end(), scanLess);
    return rows;
}

std::vector<Session> Search::leaderboard(const Registry& registry, std::size_t limit) {
    std::vector<Session> rows = registry.sessions();
    if (limit < 1) {
        return {};
    }
    if (limit > kRankLimit) {
        limit = kRankLimit;
    }
    std::sort(rows.begin(), rows.end(), rankLess);
    if (rows.size() > limit) {
        rows.resize(limit);
    }
    return rows;
}

}  // namespace engine
