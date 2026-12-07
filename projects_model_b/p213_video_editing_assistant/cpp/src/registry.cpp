#include "common.hpp"

using namespace std;
using namespace engine;

bool ClipRegistry::has(const string &cid) const {
    return items_.find(cid) != items_.end();
}

void ClipRegistry::add(const Clip &clip) {
    items_[clip.id] = clip;
    ++add_count_;
}

Clip *ClipRegistry::get(const string &cid) {
    const auto found = items_.find(cid);
    return found == items_.end() ? nullptr : &found->second;
}

const Clip *ClipRegistry::get(const string &cid) const {
    const auto found = items_.find(cid);
    return found == items_.end() ? nullptr : &found->second;
}

void ClipRegistry::replace(const Clip &clip) {
    items_[clip.id] = clip;
    ++update_count_;
}

bool ClipRegistry::drop(const string &cid) {
    const auto erased = items_.erase(cid);
    if (erased != 0) {
        ++remove_count_;
        return true;
    }
    return false;
}

vector<Clip> ClipRegistry::all() const {
    vector<Clip> result;
    result.reserve(items_.size());
    for (const auto &entry : items_) {
        result.push_back(entry.second);
    }
    return result;
}

vector<Clip> ClipRegistry::snapshot() const {
    return all();
}

void ClipRegistry::restore(const vector<Clip> &snapshot) {
    items_.clear();
    for (const Clip &clip : snapshot) {
        items_[clip.id] = clip;
    }
}

size_t ClipRegistry::size() const {
    return items_.size();
}
