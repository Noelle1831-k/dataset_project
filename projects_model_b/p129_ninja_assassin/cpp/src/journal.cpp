#include "common.hpp"
using namespace std;
using namespace engine;

Journal::Journal(size_t capacity) : capacity_(capacity) {}

size_t Journal::depth() const {
    return entries_.size();
}

void Journal::record(const string& ident, const string& op, const Target* before, const Target* after) {
    JournalEntry entry;
    entry.ident = ident;
    entry.op = op;
    if (before != nullptr) {
        entry.has_before = true;
        entry.before = *before;
    }
    if (after != nullptr) {
        entry.has_after = true;
        entry.after = *after;
    }
    entries_.push_back(entry);
    if (entries_.size() > capacity_) entries_.pop_front();
}

vector<JournalEntry> Journal::take(size_t steps) {
    if (steps > entries_.size()) steps = entries_.size();
    vector<JournalEntry> batch;
    batch.reserve(steps);
    size_t start = entries_.size() - steps;
    for (size_t index = start; index < entries_.size(); ++index) batch.push_back(entries_[index]);
    for (size_t index = 0; index < steps; ++index) entries_.pop_back();
    return batch;
}
