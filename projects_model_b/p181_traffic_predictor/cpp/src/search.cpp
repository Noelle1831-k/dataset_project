#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool filter_id_order(const FilterRow& left, const FilterRow& right) {
    return left.id < right.id;
}

bool rank_order(const RankRow& left, const RankRow& right) {
    if (left.delay != right.delay) {
        return left.delay > right.delay;
    }
    return left.id < right.id;
}

}  // namespace

vector<FilterRow> engine::filter_corridor(const Registry& registry,
                                          const string& corridor,
                                          i64 hour, i64 max_delay) {
    vector<FilterRow> rows;
    for (const Segment& segment : registry.in_corridor(corridor)) {
        if (segment.status == "OPEN") {
            Forecast forecast = predict(segment, hour);
            if (forecast.delay <= max_delay) {
                rows.push_back(FilterRow{segment.sid, forecast.delay});
            }
        }
    }
    std::sort(rows.begin(), rows.end(), filter_id_order);
    return rows;
}

Board engine::leaderboard(const Registry& registry, i64 hour, i64 limit) {
    Board board;
    for (const Segment& segment : registry.open_segments()) {
        Forecast forecast = predict(segment, hour);
        board.rows.push_back(RankRow{segment.sid, forecast.delay, forecast.level});
    }
    board.total = static_cast<i64>(board.rows.size());
    std::sort(board.rows.begin(), board.rows.end(), rank_order);
    if (limit < board.total) {
        board.rows.resize(static_cast<size_t>(limit));
    }
    return board;
}
