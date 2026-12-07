#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

static bool row_less(const RankRow &a, const RankRow &b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    if (a.pos != b.pos) {
        return a.pos > b.pos;
    }
    return a.id < b.id;
}

vector<RankRow> ordered(const RaceState &state) {
    vector<RankRow> rows;
    for (const auto &entry : state.vehicles) {
        const Vehicle &veh = entry.second;
        RankRow row;
        row.score = vehicle_score(veh, state.track_len);
        row.pos = veh.pos;
        row.speed = veh.speed;
        row.id = veh.id;
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), row_less);
    return rows;
}

string leader_id(const RaceState &state) {
    if (state.vehicles.empty()) {
        return "-";
    }
    vector<RankRow> rows = ordered(state);
    return rows[0].id;
}

Lines apply_rank(RaceState &state, const vector<string> &args) {
    if (args.size() > 1) {
        return {"ERR ARGS"};
    }
    int limit = RANK_LIMIT;
    if (args.size() == 1) {
        int val = 0;
        if (!parse_int(args[0], val)) {
            return {"ERR ARGS"};
        }
        if (val < 1 || val > RANK_LIMIT) {
            return {"ERR RANGE"};
        }
        limit = val;
    }
    if (state.vehicles.empty()) {
        return {"ERR EMPTY"};
    }
    vector<RankRow> rows = ordered(state);
    int count = static_cast<int>(rows.size());
    if (limit < count) {
        count = limit;
    }
    Lines out;
    out.push_back("RANK " + to_string(count));
    for (int i = 0; i < count; ++i) {
        const RankRow &row = rows[i];
        out.push_back(to_string(i + 1) + " " + row.id + " " + to_string(row.score) +
                      " " + to_string(row.pos) + " " + to_string(row.speed));
    }
    return out;
}
