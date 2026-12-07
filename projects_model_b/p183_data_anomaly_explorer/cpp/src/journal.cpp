#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record_create(const string &ident) {
    JournalEntry entry;
    entry.kind = "CREATE";
    entry.ident = ident;
    entry.hasSnapshot = false;
    entries_.push_back(entry);
}

void Journal::record_update(const Dataset &dataset) {
    JournalEntry entry;
    entry.kind = "UPDATE";
    entry.ident = dataset.ident;
    entry.snapshot = clone_dataset(dataset);
    entry.hasSnapshot = true;
    entries_.push_back(entry);
}

void Journal::record_remove(const Dataset &dataset) {
    JournalEntry entry;
    entry.kind = "REMOVE";
    entry.ident = dataset.ident;
    entry.snapshot = clone_dataset(dataset);
    entry.hasSnapshot = true;
    entries_.push_back(entry);
}

size_t Journal::count() const {
    return entries_.size();
}

int Journal::rollback(Registry &registry, int steps) {
    if (steps < 1 || static_cast<size_t>(steps) > entries_.size()) return -1;
    int restored = 0;
    while (restored < steps) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.kind == "CREATE") {
            registry.remove(entry.ident);
        } else if (entry.hasSnapshot) {
            registry.put(entry.snapshot);
        }
        restored += 1;
    }
    return restored;
}

string Journal::latest_ident() const {
    return entries_.empty() ? string() : entries_.back().ident;
}
