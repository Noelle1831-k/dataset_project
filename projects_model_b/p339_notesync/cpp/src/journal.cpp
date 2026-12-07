#include "common.hpp"
using namespace std;
using namespace engine;

Revision JournalLog::record(const Note &note, const string &actor,
                            const string &action) {
    Revision revision;
    revision.version = note.version;
    revision.words = note.words;
    revision.tag = note.tag;
    revision.owner = note.owner;
    revision.collaborators = note.collaborators;
    sort(revision.collaborators.begin(), revision.collaborators.end());
    revision.actor = actor;
    revision.action = action;
    history_[note.note_id].push_back(revision);
    events_.push_back({note.note_id, action});
    return revision;
}

void JournalLog::event(const Note &note, const string &action) {
    events_.push_back({note.note_id, action});
}

const vector<Revision> &JournalLog::revisions(const string &note_id) const {
    static const vector<Revision> empty;
    auto found = history_.find(note_id);
    return found == history_.end() ? empty : found->second;
}

size_t JournalLog::count(const string &note_id) const {
    auto found = history_.find(note_id);
    return found == history_.end() ? 0 : found->second.size();
}

Revision JournalLog::select_revision(const Note &note, i64 version) const {
    if (version < 1) {
        throw ProtocolError("RANGE");
    }
    if (version > note.version) {
        throw ProtocolError("NOT_FOUND");
    }
    if (version == note.version) {
        throw ProtocolError("STATE");
    }
    auto found = history_.find(note.note_id);
    if (found != history_.end()) {
        for (const Revision &revision : found->second) {
            if (revision.version == version) {
                return revision;
            }
        }
    }
    throw ProtocolError("NOT_FOUND");
}

size_t JournalLog::event_total() const {
    return events_.size();
}
