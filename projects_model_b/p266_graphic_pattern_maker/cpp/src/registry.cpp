#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::has(const string &pid) const {
    return items_.find(pid) != items_.end();
}

const Pattern *Registry::get(const string &pid) const {
    const auto found = items_.find(pid);
    return found == items_.end() ? nullptr : &found->second;
}

void Registry::add(const Pattern &pattern) {
    items_.emplace(pattern.pid, pattern);
}

void Registry::remove(const string &pid) {
    items_.erase(pid);
}

void Registry::replace(const Pattern &pattern) {
    items_[pattern.pid] = pattern;
}

vector<Pattern> Registry::all() const {
    vector<Pattern> result;
    result.reserve(items_.size());
    for (const auto &entry : items_) result.push_back(entry.second);
    sort(result.begin(), result.end(), [](const Pattern &left, const Pattern &right) {
        return left.pid < right.pid;
    });
    return result;
}

size_t Registry::size() const {
    return items_.size();
}

Snapshot Registry::snapshot() const {
    Snapshot copy;
    for (const auto &entry : items_) copy.items.emplace(entry.first, entry.second);
    return copy;
}

void Registry::restore(const Snapshot &snapshot) {
    items_.clear();
    for (const auto &entry : snapshot.items) items_.emplace(entry.first, entry.second);
}
