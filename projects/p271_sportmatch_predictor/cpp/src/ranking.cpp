#include "app.hpp"

using namespace std;

struct RankRow {
    string tid;
    long long points;
    long long gd;
};

static bool rank_before(const RankRow &a, const RankRow &b) {
    if (a.points != b.points) {
        return a.points > b.points;
    }
    if (a.gd != b.gd) {
        return a.gd > b.gd;
    }
    return a.tid < b.tid;
}

vector<string> cmd_rank(const vector<string> &tokens, Store &store, History &hist) {
    vector<string> out;
    if (!arg_count(tokens, 1)) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    long long limit = 0;
    if (!parse_nonneg(tokens[1], limit)) {
        out.push_back("ERR BAD_INT");
        return out;
    }
    vector<RankRow> rows;
    vector<string> ids = team_ids(store);
    for (size_t i = 0; i < ids.size(); i += 1) {
        const Team &team = store.teams.at(ids[i]);
        RankRow row;
        row.tid = ids[i];
        row.points = 3 * team.w + team.d;
        row.gd = team.gf - team.ga;
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), rank_before);
    long long shown = static_cast<long long>(rows.size());
    if (limit < shown) {
        shown = limit;
    }
    out.push_back("RANK " + to_string(shown));
    long long pos = 0;
    while (pos < shown) {
        const RankRow &row = rows[static_cast<size_t>(pos)];
        string line = "RANK " + to_string(pos + 1) + " " + row.tid;
        line += " " + to_string(row.points) + " " + to_string(row.gd);
        out.push_back(line);
        pos += 1;
    }
    (void)hist;
    return out;
}
