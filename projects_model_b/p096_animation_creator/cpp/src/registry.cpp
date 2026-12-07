#include "common.hpp"

using namespace std;
using namespace engine;

size_t Registry::count() const {
    return tracks.size();
}

Track *Registry::find(const string &name) {
    for (Track &track : tracks) {
        if (track.name == name) {
            return &track;
        }
    }
    return nullptr;
}

const Track *Registry::find(const string &name) const {
    for (const Track &track : tracks) {
        if (track.name == name) {
            return &track;
        }
    }
    return nullptr;
}

bool Registry::add(const Track &track) {
    if (find(track.name) != nullptr ||
        tracks.size() >= static_cast<size_t>(MAX_TRACKS)) {
        return false;
    }
    auto at = lower_bound(tracks.begin(), tracks.end(), track.name,
        [](const Track &item, const string &name) { return item.name < name; });
    tracks.insert(at, track);
    return true;
}

bool Registry::add_key(Track *track, const Keyframe &key) {
    if (track == nullptr || track->find(key.frame) != nullptr) {
        return false;
    }
    track->keys.push_back(key);
    track->sort_keys();
    return true;
}

bool Registry::remove_key(Track *track, i64 frame) {
    if (track == nullptr) {
        return false;
    }
    auto at = find_if(track->keys.begin(), track->keys.end(),
        [frame](const Keyframe &key) { return key.frame == frame; });
    if (at == track->keys.end()) {
        return false;
    }
    track->keys.erase(at);
    return true;
}
