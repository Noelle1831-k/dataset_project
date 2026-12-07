#include "common.hpp"
using namespace std;
using namespace engine;

static bool matchesFilter(const Territory &entity, const LeaderboardFilter &filter) {
    if (filter.hasRegion && entity.region != filter.region) return false;
    if (filter.hasSegment && entity.segment != filter.segment) return false;
    if (filter.hasProduct && entity.product != filter.product) return false;
    if (filter.hasMinScore && territoryScore(entity) < filter.minScore) return false;
    return true;
}

static bool rankedBefore(const Territory &left, const Territory &right) {
    const i64 leftScore = territoryScore(left);
    const i64 rightScore = territoryScore(right);
    if (leftScore != rightScore) return leftScore > rightScore;
    const i64 leftAtt = attainmentBps(left);
    const i64 rightAtt = attainmentBps(right);
    if (leftAtt != rightAtt) return leftAtt > rightAtt;
    if (left.revenue != right.revenue) return left.revenue > right.revenue;
    return left.id < right.id;
}

vector<Territory> engine::rankEntities(const Registry &registry,
                                       const LeaderboardFilter &filter,
                                       i64 limit) {
    vector<Territory> rows;
    for (const Territory &entity : registry.entities()) {
        if (matchesFilter(entity, filter)) rows.push_back(entity);
    }
    sort(rows.begin(), rows.end(), rankedBefore);
    if (limit >= 0 && static_cast<size_t>(limit) < rows.size()) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}

string engine::renderLeaderboard(const vector<Territory> &rows) {
    ostringstream out;
    out << "OK LEADERBOARD N=" << rows.size();
    for (size_t index = 0; index < rows.size(); ++index) {
        const Territory &entity = rows[index];
        out << "\nRANK=" << index + 1
            << " ID=" << entity.id
            << " SCORE=" << territoryScore(entity)
            << " ATTAINMENT_BPS=" << attainmentBps(entity)
            << " REVENUE=" << entity.revenue
            << " CUSTOMERS=" << entity.customers
            << " SHARE=" << entity.share;
    }
    return out.str();
}
