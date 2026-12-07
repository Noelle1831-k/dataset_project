#include "common.hpp"

namespace engine {
using namespace std;

bool Registry::contains(const string& id) const {
    return tracks_.count(id) != 0;
}

const Track& Registry::require(const string& id) const {
    auto found = tracks_.find(id);
    if (found == tracks_.end()) throw CliError{Status::NotFound, "id=" + id};
    return found->second;
}

Track& Registry::requireMutable(const string& id) {
    auto found = tracks_.find(id);
    if (found == tracks_.end()) throw CliError{Status::NotFound, "id=" + id};
    return found->second;
}

void Registry::add(const Track& track) {
    if (contains(track.id)) throw CliError{Status::Conflict, "id=" + track.id};
    tracks_[track.id] = track;
    totalNotes_ += static_cast<i64>(track.notes.size());
}

void Registry::replace(const Track& track) {
    auto found = tracks_.find(track.id);
    if (found != tracks_.end()) totalNotes_ -= static_cast<i64>(found->second.notes.size());
    tracks_[track.id] = track;
    totalNotes_ += static_cast<i64>(track.notes.size());
}

void Registry::drop(const string& id) {
    auto found = tracks_.find(id);
    if (found == tracks_.end()) return;
    totalNotes_ -= static_cast<i64>(found->second.notes.size());
    tracks_.erase(found);
}

void Registry::updateNotes(const string& id, const vector<int>& notes) {
    Track& track = requireMutable(id);
    totalNotes_ += static_cast<i64>(notes.size()) - static_cast<i64>(track.notes.size());
    track.notes = notes;
    track.analyzed = false;
    track.tonic = -1;
    track.mode.clear();
    track.confidence = 0;
    track.signature = 0;
}

i64 Registry::bumpRevision() {
    ++revision_;
    return revision_;
}

i64 Registry::revision() const { return revision_; }
void Registry::setRevision(i64 value) { revision_ = value; }

vector<string> Registry::activeIds() const {
    vector<string> ids;
    for (const auto& item : tracks_) ids.push_back(item.first);
    sort(ids.begin(), ids.end());
    return ids;
}

vector<Track> Registry::allTracks() const {
    vector<Track> result;
    for (const string& id : activeIds()) result.push_back(tracks_.at(id));
    return result;
}

int Registry::count() const { return static_cast<int>(tracks_.size()); }
i64 Registry::noteTotal() const { return totalNotes_; }
}
