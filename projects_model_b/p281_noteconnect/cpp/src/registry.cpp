#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::has(const string& id) const {
    return notes_.find(id) != notes_.end();
}

Note* Registry::get(const string& id) {
    auto found = notes_.find(id);
    return found == notes_.end() ? nullptr : &found->second;
}

const Note* Registry::get(const string& id) const {
    auto found = notes_.find(id);
    return found == notes_.end() ? nullptr : &found->second;
}

void Registry::add(const Note& note) {
    notes_[note.id] = note;
}

bool Registry::remove(const string& id) {
    return notes_.erase(id) > 0;
}

void Registry::restore(const Snapshot& snapshot) {
    notes_.clear();
    for (const Note& note : snapshot) {
        notes_[note.id] = note;
    }
}

size_t Registry::count() const {
    return notes_.size();
}

size_t Registry::degree(const string& id) const {
    const Note* note = get(id);
    return note == nullptr ? 0 : note->links.size();
}

vector<string> Registry::neighbors(const string& id) const {
    vector<string> result;
    const Note* note = get(id);
    if (note == nullptr) {
        return result;
    }
    result.assign(note->links.begin(), note->links.end());
    return result;
}

vector<string> Registry::ids() const {
    vector<string> result;
    result.reserve(notes_.size());
    for (const auto& entry : notes_) {
        result.push_back(entry.first);
    }
    return result;
}
