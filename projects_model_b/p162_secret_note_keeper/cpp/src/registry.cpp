#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void Registry::adjust_notebook(const string &name, int delta) {
    const int current = notebooks_[name];
    const int next = current + delta;
    if (next <= 0) {
        notebooks_.erase(name);
    } else {
        notebooks_[name] = next;
    }
}

bool Registry::add(const Note &note) {
    if (used_ids_.count(note.id) != 0) return false;
    notes_[note.id] = note;
    used_ids_.insert(note.id);
    adjust_notebook(note.notebook, 1);
    return true;
}

bool Registry::restore(const Note &note) {
    if (notes_.count(note.id) != 0) return false;
    notes_[note.id] = note;
    used_ids_.insert(note.id);
    adjust_notebook(note.notebook, 1);
    return true;
}

bool Registry::replace(const Note &note) {
    auto it = notes_.find(note.id);
    if (it == notes_.end()) return false;
    it->second = note;
    return true;
}

const Note *Registry::get(i64 id) const {
    auto it = notes_.find(id);
    return it == notes_.end() ? nullptr : &it->second;
}

bool Registry::contains(i64 id) const {
    return notes_.count(id) != 0;
}

bool Registry::was_used(i64 id) const {
    return used_ids_.count(id) != 0;
}

optional<Note> Registry::remove(i64 id) {
    auto it = notes_.find(id);
    if (it == notes_.end()) return nullopt;
    const Note note = it->second;
    notes_.erase(it);
    adjust_notebook(note.notebook, -1);
    return note;
}

size_t Registry::size() const {
    return notes_.size();
}

vector<Note> Registry::all_notes() const {
    vector<i64> ids;
    ids.reserve(notes_.size());
    for (const auto &pair : notes_) ids.push_back(pair.first);
    sort(ids.begin(), ids.end());
    vector<Note> result;
    result.reserve(ids.size());
    for (const i64 id : ids) result.push_back(notes_.at(id));
    return result;
}

int Registry::notebook_count(const string &name) const {
    auto it = notebooks_.find(name);
    return it == notebooks_.end() ? 0 : it->second;
}

}  // namespace engine
