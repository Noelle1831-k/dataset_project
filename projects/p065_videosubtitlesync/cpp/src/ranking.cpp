#include "app.hpp"

using namespace std;

struct RankRow {
    string tid;
    int cues;
    ll total;
};

static vector<RankRow> rankTracks(Store &store) {
    vector<Track *> tracks = store.activeTracks();
    vector<RankRow> rows;
    for (size_t i = 0; i < tracks.size(); i += 1) {
        RankRow row;
        row.tid = tracks[i]->tid;
        row.cues = (int)tracks[i]->cues.size();
        row.total = 0;
        for (size_t j = 0; j < tracks[i]->cues.size(); j += 1) {
            row.total += effectiveDuration(*tracks[i], tracks[i]->cues[j]);
        }
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.cues != right.cues) {
            return left.cues > right.cues;
        }
        if (left.total != right.total) {
            return left.total > right.total;
        }
        return left.tid < right.tid;
    });
    return rows;
}

vector<string> doTop(Store &store, const vector<string> &args) {
    vector<string> lines;
    if (!arity(args, 1)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    ll limit = 0;
    if (!parseBounded(args[0], 1, 100, limit)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    vector<RankRow> rows = rankTracks(store);
    size_t picked = rows.size();
    if (picked > (size_t)limit) {
        picked = (size_t)limit;
    }
    lines.push_back("TOP " + to_string(picked));
    for (size_t i = 0; i < picked; i += 1) {
        lines.push_back("T " + rows[i].tid + " " + to_string(rows[i].cues) + " " + to_string(rows[i].total));
    }
    lines.push_back("END");
    return lines;
}

const Track *bestTrack(Store &store) {
    vector<RankRow> rows = rankTracks(store);
    if (rows.empty()) {
        return NULL;
    }
    return store.find(rows[0].tid);
}
