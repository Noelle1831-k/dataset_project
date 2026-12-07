#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const Note *before, const Note &after) {
    Entry entry;
    entry.nid = after.nid;
    if (before != nullptr) {
        entry.had_before = true;
        entry.before = clone_note(*before);
    }
    entries_.push_back(entry);
}

int Journal::size() const {
    return static_cast<int>(entries_.size());
}

int Journal::undo(int count, Registry &registry) {
    int undone = 0;
    while (undone < count && !entries_.empty()) {
        Entry entry = entries_.back();
        entries_.pop_back();
        if (entry.had_before) {
            registry.put(entry.before);
        } else {
            registry.drop(entry.nid);
        }
        undone += 1;
    }
    return undone;
}
