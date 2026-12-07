#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
i64 percentile(vector<i64> values, i64 percent) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    const size_t index = static_cast<size_t>((values.size() - 1) * percent / 100);
    return values[index];
}
}  // namespace

Summary engine::summarize(const vector<const Player *> &players) {
    Summary summary;
    summary.count = static_cast<i64>(players.size());
    if (players.empty()) {
        return summary;
    }
    i64 total_impact = 0;
    vector<i64> points;
    vector<i64> impacts;
    for (const Player *player : players) {
        total_impact += player->impact();
        points.push_back(player->points);
        impacts.push_back(player->impact());
    }
    summary.mean_impact = total_impact / summary.count;
    summary.median_points = percentile(points, 50);
    summary.p90_impact = percentile(impacts, 90);
    vector<const Player *> ordered = players;
    sort(ordered.begin(), ordered.end(), [](const Player *left, const Player *right) {
        const i64 left_value = left->impact();
        const i64 right_value = right->impact();
        if (left_value != right_value) {
            return left_value > right_value;
        }
        return left->player_id < right->player_id;
    });
    summary.leader = ordered.front();
    return summary;
}

string engine::render_player(const Player &player) {
    ostringstream out;
    out << "PLAYER id=" << player.player_id << " name=" << player.name
        << " sport=" << player.sport << " team=" << player.team
        << " rating=" << player.rating << " games=" << player.games
        << " wins=" << player.wins << " draws=" << player.draws
        << " points=" << player.points << " assists=" << player.assists
        << " minutes=" << player.minutes << " impact=" << player.impact()
        << " efficiency=" << player.efficiency();
    return out.str();
}

vector<string> engine::render_ranking(const vector<const Player *> &rows,
                                      const string &metric_name) {
    vector<string> lines;
    for (size_t index = 0; index < rows.size(); ++index) {
        const Player *player = rows[index];
        ostringstream out;
        out << "rank=" << (index + 1) << " id=" << player->player_id
            << " name=" << player->name << " team=" << player->team
            << " value=" << player->metric(metric_name);
        lines.push_back(out.str());
    }
    return lines;
}

vector<string> engine::render_summary(const Summary &summary) {
    if (summary.count == 0 || summary.leader == nullptr) {
        return {};
    }
    ostringstream mean_line;
    mean_line << "MEAN_IMPACT value=" << summary.mean_impact;
    ostringstream median_line;
    median_line << "MEDIAN_POINTS value=" << summary.median_points;
    ostringstream p90_line;
    p90_line << "P90_IMPACT value=" << summary.p90_impact;
    ostringstream top_line;
    top_line << "TOP id=" << summary.leader->player_id
             << " value=" << summary.leader->impact();
    return {
        "SUMMARY count=" + to_string(summary.count),
        mean_line.str(),
        median_line.str(),
        p90_line.str(),
        top_line.str(),
        "END",
    };
}
