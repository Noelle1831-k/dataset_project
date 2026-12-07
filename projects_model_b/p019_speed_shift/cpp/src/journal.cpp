#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const string &raceId, const string &carId, i64 tick,
                     const unordered_map<string, Entrant> &entrants) {
    JournalEntry entry;
    entry.race = raceId;
    entry.car = carId;
    entry.tick = tick;
    entry.entrants = entrants;
    entries_.push_back(entry);
}

bool Journal::rewind(const string &raceId, JournalEntry &out) {
    for (auto it = entries_.rbegin(); it != entries_.rend(); ++it) {
        if (it->race == raceId) {
            out = *it;
            entries_.erase(std::next(it).base());
            return true;
        }
    }
    return false;
}

size_t Journal::depth() const {
    return entries_.size();
}
