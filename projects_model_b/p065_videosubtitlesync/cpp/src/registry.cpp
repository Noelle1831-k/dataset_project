#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::add(const Track &track) {
    items_.emplace(track.id, track);
    created_ += 1;
}

void Registry::put(const Track &track) {
    items_[track.id] = track;
}

bool Registry::exists(const string &id) const {
    return items_.find(id) != items_.end();
}

Track *Registry::get(const string &id) {
    auto found = items_.find(id);
    if (found == items_.end()) return nullptr;
    return &found->second;
}

bool Registry::remove(const string &id) {
    auto found = items_.find(id);
    if (found == items_.end()) return false;
    items_.erase(found);
    removed_ += 1;
    return true;
}

i64 Registry::count() const {
    return static_cast<i64>(items_.size());
}

vector<Track> Registry::tracks_sorted() const {
    vector<Track> result;
    result.reserve(items_.size());
    for (const auto &entry : items_) result.push_back(entry.second);
    return result;
}

Snapshot Registry::snapshot() const {
    Snapshot saved;
    saved.tracks = items_;
    saved.created = created_;
    saved.removed = removed_;
    return saved;
}

void Registry::restore(const Snapshot &saved) {
    items_ = saved.tracks;
    created_ = saved.created;
    removed_ = saved.removed;
}

i64 Registry::created_count() const {
    return created_;
}

i64 Registry::removed_count() const {
    return removed_;
}
