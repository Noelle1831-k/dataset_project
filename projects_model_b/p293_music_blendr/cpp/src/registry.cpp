#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::contains(const string &id) const {
    return items_.count(id) != 0;
}

const Track *Registry::find(const string &id) const {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

void Registry::put(const Track &track) {
    items_[track.id] = track;
}

bool Registry::remove(const string &id) {
    return items_.erase(id) != 0;
}

size_t Registry::count() const {
    return items_.size();
}

vector<Track> Registry::all() const {
    vector<Track> tracks;
    tracks.reserve(items_.size());
    for (const auto &entry : items_) tracks.push_back(entry.second);
    return tracks;
}

map<string, Track> Registry::export_state() const {
    return items_;
}

void Registry::restore_state(const map<string, Track> &state) {
    items_ = state;
}
