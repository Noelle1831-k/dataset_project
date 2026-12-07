#include "app.hpp"

using namespace std;

long long bountyOf(const Monster &mon) {
    return static_cast<long long>(mon.reward) + static_cast<long long>(mon.threat) * 100LL;
}

bool rankLess(const RankRow &left, const RankRow &right) {
    if (left.bounty != right.bounty) {
        return left.bounty > right.bounty;
    }
    if (left.threat != right.threat) {
        return left.threat > right.threat;
    }
    return left.id < right.id;
}

vector<RankRow> rankRows(const World &world, int limit) {
    vector<RankRow> rows;
    vector<Monster> hunted = huntedRoster(world);
    for (size_t i = 0; i < hunted.size(); i++) {
        RankRow row;
        row.id = hunted[i].id;
        row.threat = hunted[i].threat;
        row.bounty = bountyOf(hunted[i]);
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), rankLess);
    if (limit < static_cast<int>(rows.size())) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}

vector<string> handleRank(World &world, const vector<string> &tokens) {
    vector<long long> args;
    if (!parseArgs(tokens, 1, args)) {
        return err("ARGS");
    }
    long long limit = args[0];
    if (!inRange(limit, 1, MAX_UNDO)) {
        return err("RANGE");
    }

    vector<RankRow> rows = rankRows(world, static_cast<int>(limit));
    vector<string> lines;
    lines.push_back("TOP " + to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i++) {
        const RankRow &row = rows[i];
        lines.push_back("R " + to_string(i + 1) + " " + to_string(row.id) + " " +
                        to_string(row.bounty) + " " + to_string(row.threat));
    }
    return lines;
}
