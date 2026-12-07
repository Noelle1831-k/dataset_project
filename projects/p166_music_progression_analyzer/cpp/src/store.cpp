#include "app.hpp"
#include <algorithm>

const int QUALITY_TENSION[7] = {0, 1, 3, 4, 2, 2, 1};
const int MAJOR_SCALE[7] = {0, 2, 4, 5, 7, 9, 11};
const int MINOR_SCALE[7] = {0, 2, 3, 5, 7, 8, 10};

int Track::length() const {
    return static_cast<int>(chords.size());
}

Track Track::clone() const {
    Track copy;
    copy.tid = tid;
    copy.root = root;
    copy.mode = mode;
    copy.tempo = tempo;
    copy.chords = chords;
    return copy;
}

Track *Store::get(const std::string &tid) {
    std::map<std::string, Track>::iterator it = tracks.find(tid);
    if (it == tracks.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Store::exists(const std::string &tid) const {
    return tracks.find(tid) != tracks.end();
}

int Store::count() const {
    return static_cast<int>(order.size());
}

void Store::put(const Track &track) {
    if (tracks.find(track.tid) == tracks.end()) {
        order.push_back(track.tid);
    }
    tracks[track.tid] = track;
}

void Store::remove(const std::string &tid) {
    std::map<std::string, Track>::iterator it = tracks.find(tid);
    if (it == tracks.end()) {
        return;
    }
    tracks.erase(it);
    std::vector<std::string>::iterator pos = std::find(order.begin(), order.end(), tid);
    if (pos != order.end()) {
        order.erase(pos);
    }
}

void Store::restore(const std::string &tid, const Track *snapshot) {
    if (snapshot == nullptr) {
        remove(tid);
        return;
    }
    put(*snapshot);
}

std::vector<Track> Store::allTracks() const {
    std::vector<Track> rows;
    for (std::size_t i = 0; i < order.size(); i += 1) {
        std::map<std::string, Track>::const_iterator it = tracks.find(order[i]);
        if (it != tracks.end()) {
            rows.push_back(it->second);
        }
    }
    return rows;
}
