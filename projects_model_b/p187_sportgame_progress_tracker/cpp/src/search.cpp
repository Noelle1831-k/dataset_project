#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

EngineError searchError(Status status, const string &code) {
    return {status, code};
}

} // namespace

RankingService::RankingService(const Registry &registry) : registry_(registry) {}

RankingResult RankingService::leaderboard(const string &sport, i64 limit) const {
    validateSport(sport);
    vector<RankRow> rows;
    for (const auto &item : registry_.all()) {
        const Athlete &athlete = item.second;
        if (athlete.sport != sport || athlete.records.empty()) {
            continue;
        }
        RankRow row;
        row.athlete = athlete.athleteId;
        row.games = static_cast<i64>(athlete.records.size());
        for (const auto &recordItem : athlete.records) {
            const Performance &record = recordItem.second;
            row.total += record.score;
            if (record.score > row.best) {
                row.best = record.score;
            }
        }
        rows.push_back(row);
    }
    if (rows.empty()) {
        throw searchError(Status::Empty, "EMPTY");
    }
    sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.best != right.best) {
            return left.best > right.best;
        }
        if (left.total != right.total) {
            return left.total > right.total;
        }
        return left.athlete < right.athlete;
    });
    RankingResult result;
    result.total = rows.size();
    result.rows = rows;
    if (limit < static_cast<i64>(result.rows.size())) {
        result.rows.resize(static_cast<size_t>(limit));
    }
    return result;
}
