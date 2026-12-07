#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(JournalEntry::Kind kind, const string &track_id,
                     const Cue &cue, const Cue &previous) {
    JournalEntry entry;
    entry.kind = kind;
    entry.track_id = track_id;
    entry.cue = cue;
    entry.previous = previous;
    entries_.push_back(entry);
}

size_t Journal::size() const {
    return entries_.size();
}

vector<JournalEntry> Journal::rewind(int steps) {
    if (entries_.empty()) {
        throw AppError(Status::Empty);
    }
    if (steps < 1 || static_cast<size_t>(steps) > entries_.size()) {
        throw AppError(Status::Range);
    }
    vector<JournalEntry> detached;
    for (int index = 0; index < steps; ++index) {
        detached.push_back(entries_.back());
        entries_.pop_back();
    }
    return detached;
}
