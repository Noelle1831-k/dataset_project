#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const Hero &hero) {
    vector<Hero> &bucket = entries_[hero.id];
    bucket.push_back(hero);
    if (bucket.size() > 512) {
        bucket.erase(bucket.begin());
    }
}

bool Journal::replay(const string &id, i64 steps, Hero &out) {
    auto slot = entries_.find(id);
    if (slot == entries_.end()) {
        return false;
    }
    vector<Hero> &bucket = slot->second;
    i64 size = static_cast<i64>(bucket.size());
    if (steps <= 0 || steps > size) {
        return false;
    }
    i64 index = size - steps;
    out = bucket[static_cast<size_t>(index)];
    bucket.resize(static_cast<size_t>(index));
    return true;
}

size_t Journal::depth(const string &id) const {
    auto slot = entries_.find(id);
    return slot == entries_.end() ? 0 : slot->second.size();
}
