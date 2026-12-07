#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::has(const string &id) const {
    return items_.count(id) != 0;
}

void Registry::add(const Element &entry) {
    if (items_.count(entry.id)) throw EngineError{Status::Dup};
    items_[entry.id] = entry;
}

const Element &Registry::get(const string &id) const {
    auto found = items_.find(id);
    if (found == items_.end()) throw EngineError{Status::NotFound};
    return found->second;
}

void Registry::replace(const Element &entry) {
    if (!items_.count(entry.id)) throw EngineError{Status::NotFound};
    items_[entry.id] = entry;
}

Element Registry::remove(const string &id) {
    Element entry = get(id);
    items_.erase(id);
    return entry;
}

vector<Element> Registry::all() const {
    vector<Element> entries;
    for (const auto &pair : items_) entries.push_back(pair.second);
    sort(entries.begin(), entries.end(),
         [](const Element &a, const Element &b) { return a.id < b.id; });
    return entries;
}

vector<Element> Registry::snapshot() const {
    return all();
}

void Registry::restore(const vector<Element> &records) {
    items_.clear();
    for (const Element &entry : records) items_[entry.id] = entry;
}

i64 Registry::count() const {
    return static_cast<i64>(items_.size());
}

map<string, i64> Registry::kind_counts() const {
    map<string, i64> counts{{"shape", 0}, {"icon", 0}, {"image", 0}, {"label", 0}};
    for (const auto &pair : items_) ++counts[pair.second.kind];
    return counts;
}

map<i64, i64> Registry::layer_counts() const {
    map<i64, i64> counts;
    for (const auto &pair : items_) ++counts[pair.second.layer];
    return counts;
}
