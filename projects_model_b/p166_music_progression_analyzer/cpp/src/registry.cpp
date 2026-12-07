#include "common.hpp"

using namespace std;
using namespace engine;

const Track *Registry::find(const string &ident) const {
    auto found = tracks_.find(ident);
    return found == tracks_.end() ? nullptr : &found->second;
}

Track *Registry::find(const string &ident) {
    auto found = tracks_.find(ident);
    return found == tracks_.end() ? nullptr : &found->second;
}

void Registry::insert(const Track &track) {
    if (find(track.ident) != nullptr) {
        throw EngineError("DUPLICATE_ID");
    }
    tracks_.emplace(track.ident, track);
}

void Registry::replace(const Track &track) {
    auto found = tracks_.find(track.ident);
    if (found == tracks_.end()) {
        throw EngineError("NOT_FOUND");
    }
    found->second = track;
}

void Registry::remove(const string &ident) {
    if (tracks_.erase(ident) == 0) {
        throw EngineError("NOT_FOUND");
    }
}

int Registry::count() const {
    return static_cast<int>(tracks_.size());
}

vector<Track> Registry::values() const {
    vector<Track> result;
    for (const auto &entry : tracks_) {
        result.push_back(entry.second);
    }
    return result;
}

RegistryState Registry::snapshot() const {
    return RegistryState{version_, tracks_};
}

void Registry::restore(const RegistryState &state) {
    version_ = state.version;
    tracks_ = state.tracks;
}

pair<int, int> Registry::counters() const {
    int major = 0;
    int minor = 0;
    for (const auto &entry : tracks_) {
        if (entry.second.mode == "major") {
            major += 1;
        } else {
            minor += 1;
        }
    }
    return {major, minor};
}
