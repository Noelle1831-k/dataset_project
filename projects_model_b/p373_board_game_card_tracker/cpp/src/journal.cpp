#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const string &kind, const string &id) {
    JournalEntry entry;
    entry.kind = kind;
    entry.cardId = id;
    entries_.push_back(entry);
}

void Journal::record(const string &kind, const string &id, const Card &card) {
    JournalEntry entry;
    entry.kind = kind;
    entry.cardId = id;
    entry.card = card;
    entry.hasCard = true;
    entries_.push_back(entry);
}

size_t Journal::depth() const {
    return entries_.size();
}

vector<JournalEntry> Journal::replay(size_t steps) {
    vector<JournalEntry> popped;
    popped.reserve(steps);
    for (size_t index = 0; index < steps; ++index) {
        popped.push_back(entries_.back());
        entries_.pop_back();
    }
    return popped;
}

void Journal::clear() {
    entries_.clear();
}
