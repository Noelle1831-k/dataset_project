#include "app.hpp"

using namespace std;
using namespace jam;

namespace jam {

long long sortValue(const Track &track, const string &key) {
    if (key == "score") {
        return trackScore(track);
    }
    if (key == "id") {
        return 0;
    }
    if (key == "tempo") {
        return track.tempo;
    }
    return track.duration;
}

vector<Track> order(const vector<Track> &rows, const string &key, bool descending) {
    vector<Track> copy = rows;
    if (key == "id") {
        sort(copy.begin(), copy.end(), [descending](const Track &a, const Track &b) {
            if (a.id == b.id) {
                return false;
            }
            if (descending) {
                return a.id > b.id;
            }
            return a.id < b.id;
        });
        return copy;
    }
    int sign = descending ? -1 : 1;
    sort(copy.begin(), copy.end(), [key, sign](const Track &a, const Track &b) {
        long long pa = (long long)sign * sortValue(a, key);
        long long pb = (long long)sign * sortValue(b, key);
        if (pa != pb) {
            return pa < pb;
        }
        return a.id < b.id;
    });
    return copy;
}

vector<Track> topK(const vector<Track> &rows, const string &key, int k, bool descending) {
    vector<Track> ordered = order(rows, key, descending);
    if (k < 0 || k >= (int)ordered.size()) {
        return ordered;
    }
    ordered.resize(k);
    return ordered;
}

void packLanes(const vector<Track> &rows, vector<Lane> &lanes, int &span) {
    vector<Track> ordered = rows;
    sort(ordered.begin(), ordered.end(), [](const Track &a, const Track &b) {
        if (a.start != b.start) {
            return a.start < b.start;
        }
        return a.id < b.id;
    });
    for (size_t i = 0; i < ordered.size(); i++) {
        const Track &track = ordered[i];
        int start = track.start;
        int end = start + track.duration;
        bool placed = false;
        size_t idx = 0;
        while (idx < lanes.size()) {
            if (lanes[idx].end <= start) {
                lanes[idx].end = end;
                lanes[idx].rows.push_back(track);
                placed = true;
                break;
            }
            idx++;
        }
        if (!placed) {
            Lane lane;
            lane.end = end;
            lane.rows.push_back(track);
            lanes.push_back(lane);
        }
    }
    span = 0;
    for (size_t i = 0; i < lanes.size(); i++) {
        if (lanes[i].end > span) {
            span = lanes[i].end;
        }
    }
}

}  // namespace jam
