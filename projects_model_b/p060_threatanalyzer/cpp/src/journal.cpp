#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const string &kind, const Threat *before, const Threat *after) {
    if (kind != "add" && kind != "update" && kind != "remove") fail("syntax");
    JournalEntry entry;
    entry.kind = kind;
    if (before != nullptr) entry.before = *before;
    if (after != nullptr) entry.after = *after;
    entries_.push_back(entry);
}

vector<JournalEntry> Journal::rewind(size_t steps) {
    vector<JournalEntry> undone;
    undone.reserve(steps);
    for (size_t index = 0; index < steps; ++index) {
        undone.push_back(entries_.back());
        entries_.pop_back();
    }
    return undone;
}

size_t Journal::count() const { return entries_.size(); }
