#include "common.hpp"

using namespace std;
using namespace engine;

i64 Registry::next_seq() {
    sequence += 1;
    return sequence;
}

bool Registry::contains(const std::string& ident) const {
    return items.count(ident) != 0;
}

Snippet* Registry::find(const std::string& ident) {
    auto slot = items.find(ident);
    return slot == items.end() ? nullptr : &slot->second;
}

const Snippet* Registry::find(const std::string& ident) const {
    auto slot = items.find(ident);
    return slot == items.end() ? nullptr : &slot->second;
}

void Registry::put(const Snippet& snippet) {
    auto existing = items.find(snippet.ident);
    if (existing != items.end()) lang_counts[existing->second.lang] -= 1;
    items[snippet.ident] = snippet;
    lang_counts[snippet.lang] += 1;
}

bool Registry::remove(const std::string& ident, Snippet* removed) {
    auto slot = items.find(ident);
    if (slot == items.end()) return false;
    if (removed != nullptr) *removed = slot->second;
    lang_counts[slot->second.lang] -= 1;
    items.erase(slot);
    return true;
}

i64 Registry::count() const {
    return static_cast<i64>(items.size());
}

i64 Registry::lang_count(const std::string& lang) const {
    auto slot = lang_counts.find(lang);
    return slot == lang_counts.end() ? 0 : slot->second;
}

std::vector<Snippet> Registry::all() const {
    vector<string> keys;
    keys.reserve(items.size());
    for (const auto& entry : items) keys.push_back(entry.first);
    sort(keys.begin(), keys.end());
    vector<Snippet> result;
    result.reserve(keys.size());
    for (const string& key : keys) result.push_back(items.at(key));
    return result;
}

i64 Registry::total_loc() const {
    i64 total = 0;
    for (const auto& entry : items) total += entry.second.loc;
    return total;
}

i64 Registry::total_cyclo() const {
    i64 total = 0;
    for (const auto& entry : items) total += entry.second.cyclo;
    return total;
}
