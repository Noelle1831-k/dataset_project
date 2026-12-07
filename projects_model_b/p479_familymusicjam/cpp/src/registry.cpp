#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

bool Registry::has(const string &id) const {
    return tracks_.find(id) != tracks_.end();
}

bool Registry::empty() const {
    return tracks_.empty();
}

size_t Registry::size() const {
    return tracks_.size();
}

const Track *Registry::lookup(const string &id) const {
    auto probe = tracks_.find(id);
    if (probe == tracks_.end()) {
        return nullptr;
    }
    return &probe->second;
}

Track *Registry::lookupMutable(const string &id) {
    auto probe = tracks_.find(id);
    if (probe == tracks_.end()) {
        return nullptr;
    }
    return &probe->second;
}

void Registry::bump(const string &instrument, i64 delta) {
    counts_[instrument] += delta;
}

void Registry::insert(const Track &track) {
    tracks_[track.id] = track;
    bump(track.instrument, 1);
}

void Registry::erase(const string &id) {
    auto probe = tracks_.find(id);
    if (probe == tracks_.end()) {
        return;
    }
    bump(probe->second.instrument, -1);
    tracks_.erase(probe);
}

vector<Track> Registry::allTracks() const {
    vector<Track> out;
    out.reserve(tracks_.size());
    for (const auto &entry : tracks_) {
        out.push_back(entry.second);
    }
    return out;
}

size_t Registry::distinctInstruments() const {
    size_t seen = 0;
    for (const auto &entry : counts_) {
        if (entry.second > 0) {
            ++seen;
        }
    }
    return seen;
}

map<string, Track> Registry::snapshot() const {
    return tracks_;
}

void Registry::restore(const map<string, Track> &state) {
    tracks_ = state;
    counts_.clear();
    for (const auto &entry : tracks_) {
        bump(entry.second.instrument, 1);
    }
}

}  // namespace engine
