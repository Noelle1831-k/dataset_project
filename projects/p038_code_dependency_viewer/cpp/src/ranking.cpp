#include "app.hpp"

using namespace std;

static bool row_before(const RankRow &r1, const RankRow &r2) {
    if (r1.impact != r2.impact) {
        return r1.impact > r2.impact;
    }
    if (r1.lines != r2.lines) {
        return r1.lines > r2.lines;
    }
    return r1.id < r2.id;
}

vector<RankRow> rank_rows(const Store &st) {
    vector<RankRow> rows;
    vector<string> ids = sorted_ids(st);
    for (size_t i = 0; i < ids.size(); i += 1) {
        const Module *m = get_module(st, ids[i]);
        if (m == NULL) {
            continue;
        }
        RankRow row;
        row.id = ids[i];
        row.lines = m->lines;
        row.impact = (long long)impact_set(st, ids[i]).size();
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), row_before);
    return rows;
}

vector<RankRow> top_rows(const Store &st, long long k) {
    vector<RankRow> rows = rank_rows(st);
    if (k < (long long)rows.size()) {
        rows.resize((size_t)k);
    }
    return rows;
}

vector<string> format_top(const vector<RankRow> &rows) {
    vector<string> out;
    out.push_back("TOP " + to_string(rows.size()));
    long long rank = 1;
    for (size_t i = 0; i < rows.size(); i += 1) {
        const RankRow &r = rows[i];
        out.push_back(to_string(rank) + " " + r.id + " "
                      + to_string(r.impact) + " " + to_string(r.lines));
        rank += 1;
    }
    return out;
}
