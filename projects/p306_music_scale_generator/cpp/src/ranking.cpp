#include "app.hpp"

using namespace std;

struct RankRow {
    int neg_score;
    int span;
    string scale_id;
    int score;
};

static bool row_before(const RankRow &left, const RankRow &right) {
    if (left.neg_score != right.neg_score) {
        return left.neg_score < right.neg_score;
    }
    if (left.span != right.span) {
        return left.span < right.span;
    }
    return left.scale_id < right.scale_id;
}

int scale_score(const Scale &scale) {
    int degrees = scale.degrees();
    int span = scale.span();
    return (degrees * 1000) / (span + 1);
}

string cmd_rank(Store &store, const vector<string> &tokens) {
    if (tokens.size() < 2 || tokens.size() > 3) {
        return "ERR ARG";
    }
    long long limit = 0;
    if (!parse_int(tokens[1], limit)) {
        return "ERR ARG";
    }
    if (limit < 1 || limit > kMaxK) {
        return "ERR ARG";
    }
    int root_filter = -1;
    if (tokens.size() == 3) {
        long long value = 0;
        if (!parse_int(tokens[2], value)) {
            return "ERR ARG";
        }
        if (value < kRootMin || value > kRootMax) {
            return "ERR ARG";
        }
        root_filter = static_cast<int>(value);
    }
    vector<Scale> candidates = filter_by_root(store.all_sorted(), root_filter);
    vector<RankRow> rows;
    for (size_t index = 0; index < candidates.size(); index += 1) {
        RankRow row;
        row.score = scale_score(candidates[index]);
        row.neg_score = -row.score;
        row.span = candidates[index].span();
        row.scale_id = candidates[index].scale_id;
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), row_before);
    int emit = static_cast<int>(rows.size());
    if (emit > static_cast<int>(limit)) {
        emit = static_cast<int>(limit);
    }
    string line = "RANK " + to_string(emit);
    for (int index = 0; index < emit; index += 1) {
        line += " " + rows[index].scale_id + ":" + to_string(rows[index].score);
    }
    return line;
}
