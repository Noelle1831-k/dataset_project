#include "common.hpp"

using namespace std;
using namespace engine;

Statistics engine::calculate_statistics(const vector<i64>& values) {
    Statistics stats;
    stats.count = static_cast<i64>(values.size());
    if (values.empty()) {
        return stats;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    stats.mean = total / stats.count;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    stats.median = median(ordered);
    i64 rank = (stats.count * 9 + 9) / 10;
    stats.p90 = ordered[static_cast<size_t>(rank - 1)];
    stats.top = ordered.back();
    i64 outliers = 0;
    for (i64 value : values) {
        if (value > stats.mean + 15) {
            ++outliers;
        }
    }
    stats.outliers = outliers;
    return stats;
}

string engine::format_filter_header(const Statistics& stats) {
    return "OK FILTER count=" + to_string(stats.count) +
           " mean_skill=" + to_string(stats.mean) +
           " median_skill=" + to_string(stats.median) +
           " p90_skill=" + to_string(stats.p90) +
           " top_skill=" + to_string(stats.top) +
           " outliers=" + to_string(stats.outliers);
}

string engine::format_athlete_row(const Athlete& athlete) {
    return "ROW athlete=" + athlete.id + " team=" + athlete.team +
           " role=" + athlete.role + " skill=" + to_string(athlete.skill) +
           " stamina=" + to_string(athlete.stamina) +
           " salary=" + to_string(athlete.salary);
}

string engine::format_rank_header(const string& metric, size_t count) {
    return "OK LEADERBOARD metric=" + metric +
           " count=" + to_string(count);
}

string engine::format_rank_row(size_t position, const string& team, i64 value) {
    return "RANK pos=" + to_string(position) + " team=" + team +
           " value=" + to_string(value);
}
