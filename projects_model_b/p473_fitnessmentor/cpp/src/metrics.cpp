#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::medianEffort(const Profile &profile) {
    if (profile.sessions == 0) {
        return 0;
    }
    i64 target = (profile.sessions - 1) / 2;
    i64 seen = 0;
    for (int effort = 1; effort <= 5; ++effort) {
        seen += profile.effortHist[static_cast<size_t>(effort)];
        if (seen > target) {
            return effort;
        }
    }
    return 0;
}

string engine::leadingMuscle(const Profile &profile) {
    string best = "none";
    i64 bestValue = -1;
    for (const string &muscle : MUSCLE_ORDER) {
        i64 value = profile.musclePoints.at(muscle);
        if (value > bestValue) {
            best = muscle;
            bestValue = value;
        }
    }
    return bestValue > 0 ? best : "none";
}

vector<string> engine::reportLines(const Profile &profile) {
    i64 average = 0;
    if (profile.sessions > 0) {
        average = profile.totalEffort * 10 / profile.sessions;
    }
    vector<string> lines;
    lines.push_back("REPORT user=" + profile.user + " sessions=" + to_string(profile.sessions)
        + " points=" + to_string(profile.points)
        + " minutes=" + to_string(profile.totalMinutes)
        + " reps=" + to_string(profile.totalReps)
        + " avg_effort_x10=" + to_string(average)
        + " median_effort=" + to_string(medianEffort(profile))
        + " top_muscle=" + leadingMuscle(profile));
    return lines;
}

vector<string> engine::leaderboardLines(const string &metric, const vector<RankRow> &rows) {
    vector<string> lines;
    lines.push_back("LEADERBOARD metric=" + metric + " count=" + to_string(rows.size()));
    for (const RankRow &row : rows) {
        lines.push_back("RANK pos=" + to_string(row.position) + " user=" + row.profile.user
            + " value=" + to_string(row.value));
    }
    return lines;
}
