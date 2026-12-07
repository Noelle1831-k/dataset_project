#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool byId(const Track &left, const Track &right) {
    return left.id < right.id;
}

bool byTempo(const Track &left, const Track &right) {
    if (left.tempo != right.tempo) {
        return left.tempo < right.tempo;
    }
    return left.id < right.id;
}

bool byBars(const Track &left, const Track &right) {
    if (left.bars != right.bars) {
        return left.bars > right.bars;
    }
    return left.id < right.id;
}

bool byScore(const Track &left, const Track &right) {
    const i64 leftScore = trackScore(left);
    const i64 rightScore = trackScore(right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    if (left.level != right.level) {
        return left.level > right.level;
    }
    if (left.tempo != right.tempo) {
        return left.tempo < right.tempo;
    }
    return left.id < right.id;
}

}  // namespace

namespace engine {

vector<Track> sortTracks(vector<Track> tracks, const string &mode) {
    if (mode == "id") {
        sort(tracks.begin(), tracks.end(), byId);
    } else if (mode == "tempo") {
        sort(tracks.begin(), tracks.end(), byTempo);
    } else if (mode == "bars") {
        sort(tracks.begin(), tracks.end(), byBars);
    } else {
        sort(tracks.begin(), tracks.end(), byScore);
    }
    return tracks;
}

bool acceptsTrack(const Track &track, const string &instrument,
                  bool hasMinLevel, i64 minLevel,
                  bool hasMaxTempo, i64 maxTempo) {
    if (!instrument.empty() && track.instrument != instrument) {
        return false;
    }
    if (hasMinLevel && track.level < minLevel) {
        return false;
    }
    if (hasMaxTempo && track.tempo > maxTempo) {
        return false;
    }
    return true;
}

vector<Track> filterTracks(const vector<Track> &tracks, const string &instrument,
                           bool hasMinLevel, i64 minLevel,
                           bool hasMaxTempo, i64 maxTempo,
                           const string &mode) {
    vector<Track> selected;
    for (const Track &track : tracks) {
        if (!acceptsTrack(track, instrument, hasMinLevel, minLevel, hasMaxTempo, maxTempo)) {
            continue;
        }
        selected.push_back(track);
    }
    return sortTracks(selected, mode);
}

vector<Track> topK(const vector<Track> &tracks, i64 limit) {
    vector<Track> ordered = sortTracks(tracks, "score");
    if (limit >= static_cast<i64>(ordered.size())) {
        return ordered;
    }
    return vector<Track>(ordered.begin(), ordered.begin() + static_cast<size_t>(limit));
}

}  // namespace engine
