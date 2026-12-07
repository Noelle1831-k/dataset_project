#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::meanScore(const vector<Territory>& territories) {
    if (territories.empty()) {
        return 0;
    }
    i64 total = 0;
    for (const Territory& territory : territories) {
        total += territoryScore(territory);
    }
    return total / static_cast<i64>(territories.size());
}

i64 engine::medianPotential(const vector<Territory>& territories) {
    if (territories.empty()) {
        return 0;
    }
    vector<i64> values;
    for (const Territory& territory : territories) {
        values.push_back(territory.potential);
    }
    sort(values.begin(), values.end());
    return values[(values.size() - 1) / 2];
}

vector<string> engine::renderFilter(const vector<Territory>& territories) {
    vector<string> lines;
    lines.push_back("RESULT " + to_string(territories.size()));
    i64 total = 0;
    for (const Territory& territory : territories) {
        lines.push_back(canonicalTerritory(territory));
        total += territory.potential;
    }
    ostringstream summary;
    summary << "SUMMARY " << territories.size()
            << " mean_score=" << meanScore(territories)
            << " median_potential=" << medianPotential(territories)
            << " total_potential=" << total;
    lines.push_back(summary.str());
    return lines;
}

vector<LeaderboardRow> engine::aggregate(const vector<Territory>& territories) {
    map<string, LeaderboardRow> totals;
    for (const Territory& territory : territories) {
        LeaderboardRow& row = totals[territory.rep_id];
        row.rep = territory.rep_id;
        row.actual += territory.actual;
        row.target += territory.target;
        row.potential += territory.potential;
        row.count += 1;
    }
    vector<LeaderboardRow> rows;
    for (const auto& pair : totals) {
        rows.push_back(pair.second);
    }
    return rows;
}

vector<string> engine::leaderboard(const vector<Territory>& territories,
                                   int limit, const string& metric) {
    vector<LeaderboardRow> rows = aggregate(territories);
    for (LeaderboardRow& row : rows) {
        row.score = row.actual * 10000 / row.target;
    }
    auto metricValue = [&metric](const LeaderboardRow& row) {
        if (metric == "actual") {
            return row.actual;
        }
        if (metric == "potential") {
            return row.potential;
        }
        return row.score;
    };
    sort(rows.begin(), rows.end(), [&metricValue](const LeaderboardRow& left,
                                                  const LeaderboardRow& right) {
        i64 primary = metricValue(right) - metricValue(left);
        if (primary != 0) {
            return primary < 0;
        }
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return compareIds(left.rep, right.rep) < 0;
    });
    int shown = min(limit, static_cast<int>(rows.size()));
    vector<string> lines;
    lines.push_back("LEADERBOARD " + to_string(shown));
    for (int index = 0; index < shown; ++index) {
        const LeaderboardRow& row = rows[static_cast<size_t>(index)];
        ostringstream out;
        out << "RANK " << (index + 1) << ' ' << row.rep << ' ' << row.score << ' '
            << row.actual << ' ' << row.target << ' ' << row.potential << ' ' << row.count;
        lines.push_back(out.str());
    }
    return lines;
}
