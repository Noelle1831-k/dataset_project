#include "app.hpp"
#include <algorithm>
using namespace std;

RankRow goal_metrics(State &state, const Goal &goal) {
    long long minutes = all_minutes(state, goal.id);
    return {goal.id, progress_bps(minutes, goal.target), minutes};
}

bool rank_compare(const RankRow &left, const RankRow &right) {
    if (left.progress != right.progress) {
        return left.progress > right.progress;
    }
    if (left.minutes != right.minutes) {
        return left.minutes > right.minutes;
    }
    return left.gid < right.gid;
}

vector<string> rank_goals(State &state, int limit) {
    vector<RankRow> rows;
    for (const auto &goal : state.goals) {
        rows.push_back(goal_metrics(state, goal));
    }
    sort(rows.begin(), rows.end(), rank_compare);
    vector<string> lines;
    int count = static_cast<int>(rows.size());
    for (int i = 0; i < limit && i < count; i++) {
        lines.push_back("RANK " + to_string(i + 1) + " " + to_string(rows[i].gid) + " "
            + to_string(rows[i].progress) + " " + to_string(rows[i].minutes));
    }
    return lines;
}
