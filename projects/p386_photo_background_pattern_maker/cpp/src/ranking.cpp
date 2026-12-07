#include "app.hpp"

struct RankRow {
    int id;
    int opacity;
    long long area;
    long long score;
};

static bool rank_before(const RankRow &a, const RankRow &b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    if (a.opacity != b.opacity) {
        return a.opacity > b.opacity;
    }
    return a.id < b.id;
}

vector<string> handle_rank(App &app, const vector<string> &toks) {
    if (toks.size() != 2) {
        return {"ERR SYNTAX"};
    }
    if (!app.active) {
        return {"ERR STATE"};
    }
    long long k = 0;
    if (!parse_int(toks[1], k)) {
        return {"ERR ARG"};
    }
    if (k < 1) {
        return {"ERR RANGE"};
    }
    if (app.layers.empty()) {
        return {"ERR EMPTY"};
    }
    vector<RankRow> rows;
    for (size_t i = 0; i < app.layers.size(); i++) {
        RankRow row;
        row.id = app.layers[i].id;
        row.opacity = app.layers[i].opacity;
        row.area = net_area(app, app.layers[i]);
        row.score = (row.area * row.opacity) / 10000;
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), rank_before);
    vector<string> lines;
    for (size_t i = 0; i < rows.size(); i++) {
        if ((long long)i >= k) {
            break;
        }
        lines.push_back("RANK " + to_string(i + 1) + " " + to_string(rows[i].id) + " " +
                        to_string(rows[i].score) + " " + to_string(rows[i].area));
    }
    return lines;
}
