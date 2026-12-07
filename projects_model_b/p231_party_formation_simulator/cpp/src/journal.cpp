#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const Registry &registry, const PartyMap &parties,
                     const string &label) {
    Entry entry;
    entry.step = entries_.empty() ? 0 : entries_.back().step + 1;
    entry.label = label;
    entry.heroes = registry.snapshot();
    entry.parties = parties;
    entries_.push_back(entry);
}

bool Journal::restore(i64 step, Registry &registry, PartyMap &parties) {
    for (size_t index = 0; index < entries_.size(); ++index) {
        if (entries_[index].step != step) {
            continue;
        }
        registry.replace(entries_[index].heroes);
        parties = entries_[index].parties;
        entries_.erase(entries_.begin() + static_cast<long>(index) + 1,
                       entries_.end());
        return true;
    }
    return false;
}

i64 Journal::current_step() const {
    return entries_.empty() ? 0 : entries_.back().step;
}

size_t Journal::size() const {
    return entries_.size();
}
