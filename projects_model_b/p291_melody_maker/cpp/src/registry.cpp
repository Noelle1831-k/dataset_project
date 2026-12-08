#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void Registry::create(const Track& track) {
    tracks_[track.ident] = track;
}

Track *Registry::get(const string& ident) {
    auto found = tracks_.find(ident);
    return found == tracks_.end() ? nullptr : &found->second;
}

const Track *Registry::get(const string& ident) const {
    auto found = tracks_.find(ident);
    return found == tracks_.end() ? nullptr : &found->second;
}

void Registry::replace(const Track& track) {
    tracks_[track.ident] = track;
}

bool Registry::exists(const string& ident) const {
    return tracks_.find(ident) != tracks_.end();
}

size_t Registry::size() const {
    return tracks_.size();
}

vector<Track> Registry::ordered() const {
    vector<string> keys;
    keys.reserve(tracks_.size());
    for (const auto& entry : tracks_) keys.push_back(entry.first);
    sort(keys.begin(), keys.end());
    vector<Track> result;
    result.reserve(keys.size());
    for (const string& key : keys) result.push_back(tracks_.at(key));
    return result;
}

i64 Registry::note_total() const {
    i64 total = 0;
    for (const auto& entry : tracks_) total += static_cast<i64>(entry.second.notes.size());
    return total;
}

i64 Registry::beat_total() const {
    i64 total = 0;
    for (const auto& entry : tracks_) total += track_beats(entry.second);
    return total;
}

map<string, i64> Registry::style_counts() const {
    map<string, i64> counts;
    for (const auto& entry : tracks_) counts[entry.second.style] += 1;
    return counts;
}

}  // namespace engine
