#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::contains(const string &ident) const {
    return items_.count(ident) != 0;
}

bool Registry::add(const Reaction &reaction) {
    if (items_.count(reaction.ident) != 0) {
        return false;
    }
    items_.emplace(reaction.ident, reaction);
    return true;
}

Reaction *Registry::get(const string &ident) {
    auto found = items_.find(ident);
    return found == items_.end() ? nullptr : &found->second;
}

const Reaction *Registry::get(const string &ident) const {
    auto found = items_.find(ident);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::remove(const string &ident) {
    return items_.erase(ident) != 0;
}

vector<Reaction> Registry::all() const {
    vector<Reaction> result;
    result.reserve(items_.size());
    for (const auto &entry : items_) {
        result.push_back(entry.second);
    }
    return result;
}

int Registry::count() const {
    return static_cast<int>(items_.size());
}

i64 Registry::total_runs() const {
    i64 total = 0;
    for (const auto &entry : items_) {
        total += entry.second.runs;
    }
    return total;
}

Snapshot Registry::snapshot() const {
    return items_;
}

void Registry::restore(const Snapshot &state) {
    items_ = state;
}
