#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

i64 median_of(const vector<i64>& values) {
    if (values.empty()) {
        return 0;
    }
    size_t mid = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

i64 nearest_rank(const vector<i64>& values, i64 numerator, i64 denominator) {
    if (values.empty()) {
        return 0;
    }
    i64 width = static_cast<i64>(values.size());
    i64 index = (numerator * width + denominator - 1) / denominator - 1;
    return values[static_cast<size_t>(index)];
}

}  // namespace

ReportStats engine::evaluate_metrics(const Registry& registry,
                                     i64 hour, i64 alerts) {
    ReportStats stats;
    vector<i64> values;
    for (const Segment& segment : registry.open_segments()) {
        values.push_back(predict(segment, hour).delay);
    }
    std::sort(values.begin(), values.end());
    i64 total_delay = 0;
    for (i64 value : values) {
        total_delay += value;
    }
    i64 open = static_cast<i64>(values.size());
    stats.total = registry.count();
    stats.open = open;
    stats.closed = stats.total - open;
    stats.alerts = alerts;
    stats.mean_tenths = open == 0 ? 0 : total_delay * 10 / open;
    stats.median = median_of(values);
    stats.p90 = nearest_rank(values, 9, 10);
    stats.max_delay = values.empty() ? 0 : values.back();
    for (i64 value : values) {
        if (value >= 300) {
            stats.congested += 1;
        }
    }
    return stats;
}

string engine::format_filter(const string& corridor, i64 hour,
                             i64 max_delay, const vector<FilterRow>& rows) {
    string ids = "-";
    if (!rows.empty()) {
        ids.clear();
        for (size_t i = 0; i < rows.size(); ++i) {
            if (i != 0) {
                ids += ",";
            }
            ids += rows[i].id;
        }
    }
    return "FILTER corridor=" + corridor + " hour=" + std::to_string(hour)
        + " max_delay=" + std::to_string(max_delay)
        + " count=" + std::to_string(rows.size()) + " ids=" + ids;
}

vector<string> engine::format_leaderboard(i64 hour, i64 limit,
                                          const Board& board) {
    vector<string> lines;
    lines.push_back("LEADERBOARD hour=" + std::to_string(hour)
                    + " k=" + std::to_string(limit)
                    + " count=" + std::to_string(board.rows.size())
                    + " total=" + std::to_string(board.total));
    for (size_t i = 0; i < board.rows.size(); ++i) {
        const RankRow& row = board.rows[i];
        lines.push_back("RANK rank=" + std::to_string(i + 1)
                        + " id=" + row.id
                        + " delay_sec=" + std::to_string(row.delay)
                        + " level=" + row.level);
    }
    return lines;
}

string engine::format_report(i64 hour, const ReportStats& stats) {
    return "REPORT hour=" + std::to_string(hour)
        + " total=" + std::to_string(stats.total)
        + " open=" + std::to_string(stats.open)
        + " closed=" + std::to_string(stats.closed)
        + " alerts=" + std::to_string(stats.alerts)
        + " mean_delay_tenths=" + std::to_string(stats.mean_tenths)
        + " median_delay=" + std::to_string(stats.median)
        + " p90_delay=" + std::to_string(stats.p90)
        + " max_delay=" + std::to_string(stats.max_delay)
        + " congested=" + std::to_string(stats.congested);
}
