#include "common.hpp"

using namespace std;
using namespace engine;

i64 Registry::count() const {
    return static_cast<i64>(items_.size());
}

bool Registry::exists(const string &id) const {
    return items_.find(id) != items_.end();
}

void Registry::add(const Track &track) {
    items_[track.id] = track;
}

const Track *Registry::get(const string &id) const {
    const auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::remove(const string &id) {
    return items_.erase(id) > 0;
}

vector<const Track *> Registry::all_tracks() const {
    vector<const Track *> rows;
    for (const auto &entry : items_) {
        rows.push_back(&entry.second);
    }
    return rows;
}

Snapshot Registry::snapshot() const {
    Snapshot saved;
    for (const auto &entry : items_) {
        saved[entry.first] = clone_track(entry.second);
    }
    return saved;
}

void Registry::restore(const Snapshot &saved) {
    items_.clear();
    for (const auto &entry : saved) {
        items_[entry.first] = clone_track(entry.second);
    }
}

Registry::Aggregate Registry::aggregate() const {
    Aggregate totals;
    for (const auto &entry : items_) {
        const Track &track = entry.second;
        ++totals.tracks;
        totals.notes += static_cast<i64>(track.notes.size());
        totals.harmony += static_cast<i64>(track.harmony.size());
        totals.tension += track.tension;
        totals.score += track.score;
        totals.total_interval += track.total_interval;
        for (i64 note : track.harmony) {
            totals.min_note = min(totals.min_note, note);
            totals.max_note = max(totals.max_note, note);
        }
    }
    return totals;
}
