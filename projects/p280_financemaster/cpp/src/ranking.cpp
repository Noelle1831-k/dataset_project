#include "app.hpp"

using namespace std;

ll deptScore(ll level, ll invested) {
    ll bonus = invested / 1000;
    if (bonus > 99999) {
        bonus = 99999;
    }
    return level * 100000 + bonus;
}

static bool compareRows(const RankRow &left, const RankRow &right) {
    if (left.level != right.level) {
        return left.level > right.level;
    }
    if (left.invested != right.invested) {
        return left.invested > right.invested;
    }
    return left.name < right.name;
}

vector<RankRow> rankRows(const State &state) {
    vector<RankRow> rows;
    for (int code = 0; code < DEPT_COUNT; code += 1) {
        RankRow row;
        row.name = deptName(code);
        row.level = state.levels[code];
        row.invested = state.deptInvest[code];
        row.score = deptScore(row.level, row.invested);
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), compareRows);
    return rows;
}

vector<string> rankLines(const State &state) {
    vector<RankRow> rows = rankRows(state);
    vector<string> lines;
    ll position = 1;
    for (size_t i = 0; i < rows.size(); i += 1) {
        const RankRow &row = rows[i];
        lines.push_back("RANK " + to_string(position) + " " + row.name + " " + to_string(row.level) + " " + to_string(row.invested) + " " + to_string(row.score));
        position += 1;
    }
    return lines;
}
