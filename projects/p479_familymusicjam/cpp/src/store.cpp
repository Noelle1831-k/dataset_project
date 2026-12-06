#include "app.hpp"

using namespace std;
using namespace jam;

namespace jam {

Track makeTrack(const string &id, const string &instrument, int tempo,
                int start, int duration, int volume, int muted) {
    Track track;
    track.id = id;
    track.instrument = instrument;
    track.tempo = tempo;
    track.start = start;
    track.duration = duration;
    track.volume = volume;
    track.muted = muted;
    return track;
}

int trackScore(const Track &track) {
    int base = (track.duration / 100) * track.tempo;
    if (track.muted == 1) {
        return base;
    }
    return base + track.volume * 10;
}

bool Store::add(const Track &track) {
    if (tracks.find(track.id) != tracks.end()) {
        return false;
    }
    tracks[track.id] = track;
    return true;
}

Track *Store::get(const string &id) {
    map<string, Track>::iterator it = tracks.find(id);
    if (it == tracks.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Store::remove(const string &id, Track &out) {
    map<string, Track>::iterator it = tracks.find(id);
    if (it == tracks.end()) {
        return false;
    }
    out = it->second;
    tracks.erase(it);
    return true;
}

int Store::count() const {
    return (int)tracks.size();
}

vector<Track> Store::all() const {
    vector<Track> rows;
    map<string, Track>::const_iterator it = tracks.begin();
    while (it != tracks.end()) {
        rows.push_back(it->second);
        ++it;
    }
    return rows;
}

vector<string> Store::ids() const {
    vector<string> keys;
    map<string, Track>::const_iterator it = tracks.begin();
    while (it != tracks.end()) {
        keys.push_back(it->first);
        ++it;
    }
    return keys;
}

}  // namespace jam
