#include "app.hpp"

using namespace std;

vector<RankingRow> professional_rows(State &state, int limit) {
    vector<RankingRow> rows;
    for (size_t i = 0; i < state.profiles.size(); ++i) {
        const Profile &profile = state.profiles[i];
        if (profile.role != "pro") {
            continue;
        }
        RankingRow row;
        row.id = profile.id;
        row.accepted = accepted_for_pro(state, profile.id);
        row.score = profile.score;
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [](const RankingRow &left, const RankingRow &right) {
        if (left.accepted != right.accepted) {
            return left.accepted > right.accepted;
        }
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return compare_ident(left.id, right.id) < 0;
    });
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}

string render_ranking(State &state, int limit) {
    vector<RankingRow> rows = professional_rows(state, limit);
    string output = "RANKING " + to_string(rows.size());
    for (size_t i = 0; i < rows.size(); ++i) {
        output += "\n" + rows[i].id + " " + to_string(rows[i].accepted) +
            " " + to_string(rows[i].score);
    }
    return output;
}

string run_rank(State &state, const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    int limit = 0;
    if (!in_range(args[0], 1, 20, limit)) {
        return "ERR ARGS";
    }
    return render_ranking(state, limit);
}
