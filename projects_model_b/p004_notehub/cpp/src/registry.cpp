#include "common.hpp"

using namespace std;
using namespace engine;

Registry::Registry() = default;

i64 Registry::allocateId() {
    i64 reserved = nextId_;
    nextId_ += 1;
    return reserved;
}

void Registry::add(const Note &note) {
    notes_[note.id] = note;
    created_ += 1;
}

const Note *Registry::get(i64 id) const {
    auto found = notes_.find(id);
    return found == notes_.end() ? nullptr : &found->second;
}

void Registry::replace(const Note &note) {
    notes_[note.id] = note;
    updated_ += 1;
}

bool Registry::remove(i64 id) {
    auto found = notes_.find(id);
    if (found == notes_.end()) return false;
    notes_.erase(found);
    removed_ += 1;
    return true;
}

vector<Note> Registry::allNotes() const {
    vector<Note> result;
    for (const auto &entry : notes_) result.push_back(entry.second);
    return result;
}

RegistrySnapshot Registry::snapshot() const {
    RegistrySnapshot state;
    state.notes = notes_;
    state.nextId = nextId_;
    state.created = created_;
    state.updated = updated_;
    state.removed = removed_;
    return state;
}

void Registry::restore(const RegistrySnapshot &state) {
    notes_ = state.notes;
    nextId_ = state.nextId;
    created_ = state.created;
    updated_ = state.updated;
    removed_ = state.removed;
}
