#include "common.hpp"

using namespace std;

namespace engine {

int Registry::count() const {
    return static_cast<int>(items_.size());
}

bool Registry::containsId(const string &id) const {
    return items_.count(id) != 0;
}

const Entry *Registry::get(const string &id) const {
    auto found = items_.find(id);
    if (found == items_.end()) return nullptr;
    return &found->second;
}

vector<Entry> Registry::entries() const {
    vector<Entry> rows;
    rows.reserve(items_.size());
    for (const auto &pair : items_) rows.push_back(pair.second);
    return rows;
}

Status Registry::add(const Entry &entry) {
    if (items_.count(entry.entryId) != 0) return Status::Dup;
    if (static_cast<int>(items_.size()) >= MAX_ENTRIES) return Status::Range;
    items_[entry.entryId] = entry;
    return Status::Ok;
}

Status Registry::replace(const Entry &entry) {
    auto found = items_.find(entry.entryId);
    if (found == items_.end()) return Status::NotFound;
    found->second = entry;
    return Status::Ok;
}

bool Registry::remove(const string &id) {
    return items_.erase(id) > 0;
}

map<string, Entry> Registry::snapshot() const {
    return items_;
}

void Registry::restore(const map<string, Entry> &snapshot) {
    items_ = snapshot;
}

} // namespace engine
