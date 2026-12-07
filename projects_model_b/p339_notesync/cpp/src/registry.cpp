#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::attach(const Note &note) {
    owners_[note.owner].insert(note.note_id);
    tags_[note.tag].insert(note.note_id);
}

void Registry::detach(const Note &note) {
    auto owner_it = owners_.find(note.owner);
    if (owner_it != owners_.end()) {
        owner_it->second.erase(note.note_id);
    }
    auto tag_it = tags_.find(note.tag);
    if (tag_it != tags_.end()) {
        tag_it->second.erase(note.note_id);
    }
}

void Registry::add(const Note &note) {
    if (notes_.count(note.note_id) != 0) {
        throw ProtocolError("EXISTS");
    }
    notes_[note.note_id] = note;
    attach(note);
    active_ += 1;
    total_words_ += note.words;
}

Note &Registry::lookup(const string &note_id, bool include_deleted) {
    auto found = notes_.find(note_id);
    if (found == notes_.end() ||
        (!include_deleted && !is_active(found->second))) {
        throw ProtocolError("NOT_FOUND");
    }
    return found->second;
}

bool Registry::contains(const string &note_id) const {
    return notes_.count(note_id) != 0;
}

void Registry::tombstone(Note &note) {
    detach(note);
    note.status = DELETED;
    active_ -= 1;
    deleted_ += 1;
    total_words_ -= note.words;
}

void Registry::revive(Note &note) {
    attach(note);
    note.status = ACTIVE;
    active_ += 1;
    deleted_ -= 1;
    total_words_ += note.words;
}

void Registry::set_content(Note &note, i64 words, const string &tag,
                           const string &owner) {
    if (tag != note.tag || owner != note.owner) {
        detach(note);
        note.tag = tag;
        note.owner = owner;
        attach(note);
    }
    total_words_ += words - note.words;
    note.words = words;
}

vector<Note> Registry::active_notes() const {
    vector<Note> result;
    for (const auto &entry : notes_) {
        if (is_active(entry.second)) {
            result.push_back(entry.second);
        }
    }
    return result;
}

vector<Note> Registry::owner_notes(const string &owner) const {
    vector<Note> result;
    auto found = owners_.find(owner);
    if (found == owners_.end()) {
        return result;
    }
    for (const string &note_id : found->second) {
        auto note = notes_.find(note_id);
        if (note != notes_.end() && is_active(note->second)) {
            result.push_back(note->second);
        }
    }
    return result;
}

Counters Registry::counters() const {
    Counters result;
    result.active = active_;
    result.deleted = deleted_;
    result.words = total_words_;
    for (const auto &entry : owners_) {
        if (!entry.second.empty()) {
            result.owners += 1;
        }
    }
    return result;
}
