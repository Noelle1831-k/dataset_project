#include "common.hpp"

namespace engine::search {
using namespace std;

static bool idLess(const Track& left, const Track& right) {
    return left.id < right.id;
}

vector<Track> filterTracks(const vector<Track>& tracks, bool modeSet,
                           const string& mode, bool tonicSet,
                           int tonic, int minConfidence) {
    vector<Track> rows;
    for (const Track& track : tracks) {
        if (!track.analyzed) continue;
        if (modeSet && track.mode != mode) continue;
        if (tonicSet && track.tonic != tonic) continue;
        if (track.confidence < minConfidence) continue;
        rows.push_back(track);
    }
    sort(rows.begin(), rows.end(), idLess);
    return rows;
}

vector<Track> leaderboard(const vector<Track>& tracks, int limit,
                          bool modeSet, const string& mode) {
    vector<Track> rows;
    for (const Track& track : tracks) {
        if (!track.analyzed) continue;
        if (modeSet && track.mode != mode) continue;
        rows.push_back(track);
    }
    sort(rows.begin(), rows.end(), [](const Track& left, const Track& right) {
        if (left.confidence != right.confidence) return left.confidence > right.confidence;
        if (left.notes.size() != right.notes.size())
            return left.notes.size() > right.notes.size();
        return left.id < right.id;
    });
    if (static_cast<int>(rows.size()) > limit) rows.resize(static_cast<size_t>(limit));
    return rows;
}
}
