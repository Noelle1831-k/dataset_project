#include "app.hpp"

using namespace std;

Track *Store::find(const string &tid) {
    for (size_t i = 0; i < tracks.size(); i += 1) {
        if (tracks[i].tid == tid && tracks[i].state == ACTIVE) {
            return &tracks[i];
        }
    }
    return NULL;
}

Track *Store::raw(const string &tid) {
    for (size_t i = 0; i < tracks.size(); i += 1) {
        if (tracks[i].tid == tid) {
            return &tracks[i];
        }
    }
    return NULL;
}

bool Store::exists(const string &tid) const {
    for (size_t i = 0; i < tracks.size(); i += 1) {
        if (tracks[i].tid == tid) {
            return true;
        }
    }
    return false;
}

Track *Store::acquire(const string &tid, ll videoHash, int fps, int cap) {
    if (exists(tid)) {
        return NULL;
    }
    if ((int)tracks.size() >= MAX_TRACKS || cap > MAX_CUES) {
        return NULL;
    }
    Track track;
    track.tid = tid;
    track.videoHash = videoHash;
    track.fps = fps;
    track.cap = cap;
    track.offset = 0;
    track.bp = 10000;
    track.state = ACTIVE;
    tracks.push_back(track);
    return &tracks.back();
}

int Store::activeCount() const {
    int count = 0;
    for (size_t i = 0; i < tracks.size(); i += 1) {
        if (tracks[i].state == ACTIVE) {
            count += 1;
        }
    }
    return count;
}

vector<Track *> Store::activeTracks() {
    vector<Track *> result;
    for (size_t i = 0; i < tracks.size(); i += 1) {
        if (tracks[i].state == ACTIVE) {
            result.push_back(&tracks[i]);
        }
    }
    return result;
}

ll scaledTime(ll raw, int bp) {
    return (raw * (ll)bp + 5000) / 10000;
}

ll effectiveStart(const Track &track, const Cue &cue) {
    ll value = scaledTime(cue.start, track.bp) + track.offset;
    return value < 0 ? 0 : value;
}

ll effectiveEnd(const Track &track, const Cue &cue) {
    ll value = scaledTime(cue.end, track.bp) + track.offset;
    return value < 0 ? 0 : value;
}

ll effectiveDuration(const Track &track, const Cue &cue) {
    ll span = effectiveEnd(track, cue) - effectiveStart(track, cue);
    return span < 0 ? 0 : span;
}
