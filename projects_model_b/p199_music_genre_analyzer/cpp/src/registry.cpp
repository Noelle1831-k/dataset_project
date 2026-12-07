#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::add(const Track &track) {
    if (tracks_.find(track.id) != tracks_.end()) {
        return false;
    }
    tracks_.emplace(track.id, track);
    ++operations_;
    return true;
}

bool Registry::get(const string &id, Track &out) const {
    auto found = tracks_.find(id);
    if (found == tracks_.end()) {
        return false;
    }
    out = found->second;
    return true;
}

bool Registry::remove(const string &id, Track &out) {
    auto found = tracks_.find(id);
    if (found == tracks_.end()) {
        return false;
    }
    out = found->second;
    tracks_.erase(found);
    ++operations_;
    return true;
}

bool Registry::replace(const Track &track) {
    auto found = tracks_.find(track.id);
    if (found == tracks_.end()) {
        return false;
    }
    found->second = track;
    ++operations_;
    return true;
}

void Registry::putBack(const Track &track) {
    tracks_[track.id] = track;
}

vector<Track> Registry::all() const {
    vector<Track> result;
    result.reserve(tracks_.size());
    for (const auto &entry : tracks_) {
        result.push_back(entry.second);
    }
    sort(result.begin(), result.end(), [](const Track &left, const Track &right) {
        return left.id < right.id;
    });
    return result;
}

size_t Registry::size() const {
    return tracks_.size();
}

i64 Registry::operationCount() const {
    return operations_;
}

} // namespace engine
