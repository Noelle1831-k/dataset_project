#include "app.hpp"

using namespace std;

static bool row_before(const Row &left, const Row &right) {
    if (left.delta != right.delta) {
        return left.delta > right.delta;
    }
    if (left.avg != right.avg) {
        return left.avg > right.avg;
    }
    return left.tid < right.tid;
}

vector<Row> rank_tracks(Store &store, int k) {
    vector<Row> rows;
    map<string, Track>::iterator it = store.tracks.begin();
    while (it != store.tracks.end()) {
        Track &track = it->second;
        vector<int> values = bpm_values(track);
        Row row;
        row.tid = track.tid;
        row.count = static_cast<int>(values.size());
        row.delta = delta_total(values);
        if (row.count == 0) {
            row.avg = track.base;
        } else {
            long long total = 0;
            for (size_t i = 0; i < values.size(); i += 1) {
                total += values[i];
            }
            row.avg = total / row.count;
        }
        rows.push_back(row);
        ++it;
    }
    sort(rows.begin(), rows.end(), row_before);
    if (k < static_cast<int>(rows.size())) {
        rows.resize(static_cast<size_t>(k));
    }
    return rows;
}

string format_rank(Store &store, int k) {
    vector<Row> rows = rank_tracks(store, k);
    string out = "RANK " + to_string(k) + " " + to_string(rows.size());
    for (size_t i = 0; i < rows.size(); i += 1) {
        out += "\n#" + to_string(static_cast<int>(i) + 1) + " " + rows[i].tid + " " +
               to_string(rows[i].delta) + " " + to_string(rows[i].avg) + " " +
               to_string(rows[i].count);
    }
    return out;
}
