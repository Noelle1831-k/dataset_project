#include "common.hpp"

using namespace std;

namespace engine {

Status Registry::add(const Track &track) {
    if (has(track.ident)) {
        return Status::Dup;
    }
    if (live_count() >= CAPACITY) {
        return Status::Limit;
    }
    tracks_[track.ident] = track;
    registered_total_ += 1;
    return Status::Ok;
}

bool Registry::has(const string &ident) const {
    return tracks_.find(ident) != tracks_.end();
}

const Track *Registry::get(const string &ident) const {
    auto found = tracks_.find(ident);
    if (found == tracks_.end()) {
        return nullptr;
    }
    return &found->second;
}

void Registry::put(const Track &track) {
    tracks_[track.ident] = track;
}

bool Registry::remove(const string &ident) {
    auto found = tracks_.find(ident);
    if (found == tracks_.end()) {
        return false;
    }
    tracks_.erase(found);
    removed_total_ += 1;
    return true;
}

size_t Registry::live_count() const {
    return tracks_.size();
}

vector<Track> Registry::sorted_tracks() const {
    vector<Track> result;
    result.reserve(tracks_.size());
    for (const auto &entry : tracks_) {
        result.push_back(entry.second);
    }
    return result;
}

i64 Registry::registered_total() const {
    return registered_total_;
}

i64 Registry::removed_total() const {
    return removed_total_;
}

i64 Registry::rollback_total() const {
    return rollback_total_;
}

void Registry::note_rollback() {
    rollback_total_ += 1;
}

}  // namespace engine
