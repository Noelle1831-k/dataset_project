#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::add(const Pattern& pattern) {
    if (patterns_.find(pattern.ident) != patterns_.end()) {
        throw InputError("EXISTS", "pattern already defined");
    }
    patterns_.emplace(pattern.ident, pattern);
    by_sound_[pattern.sound].push_back(pattern.ident);
}

Pattern& Registry::get(const string& ident) {
    auto found = patterns_.find(ident);
    if (found == patterns_.end()) throw InputError("NOT_FOUND", "unknown pattern");
    return found->second;
}

bool Registry::has(const string& ident) const {
    return patterns_.find(ident) != patterns_.end();
}

vector<const Pattern*> Registry::all() const {
    vector<const Pattern*> result;
    result.reserve(patterns_.size());
    for (const auto& entry : patterns_) result.push_back(&entry.second);
    return result;
}

vector<const Pattern*> Registry::sound(const string& name) const {
    vector<const Pattern*> result;
    auto found = by_sound_.find(name);
    if (found == by_sound_.end()) return result;
    vector<string> ids = found->second;
    sort(ids.begin(), ids.end());
    for (const string& ident : ids) {
        auto pattern = patterns_.find(ident);
        if (pattern != patterns_.end()) result.push_back(&pattern->second);
    }
    return result;
}

void Registry::record_change() { ++mutations_; }
void Registry::record_placement() { ++placements_; }

Aggregate Registry::aggregate() const {
    Aggregate total;
    total.patterns = static_cast<i64>(patterns_.size());
    for (const auto& entry : patterns_) {
        total.hits += entry.second.hits();
        total.velocity_sum += entry.second.velocity_sum();
    }
    total.mutations = mutations_;
    total.placements = placements_;
    return total;
}
