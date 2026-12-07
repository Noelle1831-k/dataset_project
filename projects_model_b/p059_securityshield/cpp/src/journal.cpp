#include "common.hpp"

using namespace std;
using namespace engine;

size_t Journal::size() const { return entries_.size(); }

void Journal::record(const string& op, const string& id, const Device* previous) {
    JournalEntry entry;
    entry.op = op;
    entry.id = id;
    if (previous != nullptr) {
        entry.previous = previous->snapshot();
    }
    entries_.push_back(entry);
}

optional<JournalEntry> Journal::pop() {
    if (entries_.empty()) {
        return nullopt;
    }
    JournalEntry entry = entries_.back();
    entries_.pop_back();
    return entry;
}

void Journal::clear() { entries_.clear(); }
