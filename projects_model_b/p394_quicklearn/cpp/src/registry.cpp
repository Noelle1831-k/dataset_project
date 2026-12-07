#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Entry &entry) {
    auto inserted = items_.emplace(entry.id, entry);
    return inserted.second;
}

void Registry::replace(const Entry &entry) {
    items_[entry.id] = entry;
}

const Entry *Registry::get(const string &id) const {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

optional<Entry> Registry::remove(const string &id) {
    auto found = items_.find(id);
    if (found == items_.end()) return nullopt;
    Entry removed = found->second;
    items_.erase(found);
    return removed;
}

vector<Entry> Registry::all() const {
    vector<Entry> entries;
    entries.reserve(items_.size());
    for (const auto &pair : items_) entries.push_back(pair.second);
    sort(entries.begin(), entries.end(),
         [](const Entry &left, const Entry &right) { return left.id < right.id; });
    return entries;
}

size_t Registry::size() const {
    return items_.size();
}

size_t Registry::category_count() const {
    set<string> categories;
    for (const auto &pair : items_) categories.insert(pair.second.category);
    return categories.size();
}
