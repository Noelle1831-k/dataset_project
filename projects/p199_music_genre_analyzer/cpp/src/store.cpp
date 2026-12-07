#include "app.hpp"

Track::Track()
    : id(0), bpm(0), energy(0), acoustic(0), valence(0), duration(0) {
}

Track::Track(int trackId, int tempo, int eng, int aco, int val, int dur)
    : id(trackId), bpm(tempo), energy(eng), acoustic(aco), valence(val), duration(dur) {
}

Track Track::copy() const {
    return Track(id, bpm, energy, acoustic, valence, duration);
}

int Store::count() const {
    return static_cast<int>(tracks.size());
}

bool Store::has(int trackId) const {
    return tracks.find(trackId) != tracks.end();
}

Track *Store::get(int trackId) {
    std::map<int, Track>::iterator found = tracks.find(trackId);
    if (found == tracks.end()) {
        return NULL;
    }
    return &found->second;
}

bool Store::add(const Track &track) {
    if (has(track.id)) {
        return false;
    }
    tracks[track.id] = track;
    return true;
}

bool Store::remove(int trackId) {
    std::map<int, Track>::iterator found = tracks.find(trackId);
    if (found == tracks.end()) {
        return false;
    }
    tracks.erase(found);
    return true;
}

std::vector<Track> Store::ordered() const {
    std::vector<Track> result;
    std::map<int, Track>::const_iterator it = tracks.begin();
    while (it != tracks.end()) {
        result.push_back(it->second);
        it++;
    }
    return result;
}
