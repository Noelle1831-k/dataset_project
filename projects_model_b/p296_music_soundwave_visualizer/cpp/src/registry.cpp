#include "common.hpp"

#include <algorithm>

using namespace std;

namespace engine {

bool Registry::add(const Track &track) {
    if (find(track.id) != nullptr) return false;
    items_.push_back(track);
    return true;
}

bool Registry::put(const Track &track) {
    for (Track &item : items_) {
        if (item.id == track.id) {
            item = track;
            return true;
        }
    }
    items_.push_back(track);
    return true;
}

const Track *Registry::find(const string &track_id) const {
    for (const Track &item : items_) {
        if (item.id == track_id) return &item;
    }
    return nullptr;
}

bool Registry::remove(const string &track_id) {
    auto position = find_if(items_.begin(), items_.end(),
        [&](const Track &item) { return item.id == track_id; });
    if (position == items_.end()) return false;
    items_.erase(position);
    return true;
}

size_t Registry::count() const {
    return items_.size();
}

vector<string> Registry::ids() const {
    vector<string> result;
    for (const Track &item : items_) result.push_back(item.id);
    sort(result.begin(), result.end());
    return result;
}

vector<Track> Registry::all_tracks() const {
    vector<Track> result = items_;
    sort(result.begin(), result.end(),
        [](const Track &left, const Track &right) { return left.id < right.id; });
    return result;
}

vector<Track> Registry::snapshot() const {
    return items_;
}

void Registry::restore(const vector<Track> &saved) {
    items_ = saved;
}

}
