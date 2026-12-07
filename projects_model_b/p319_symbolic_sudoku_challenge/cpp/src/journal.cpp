#include "common.hpp"
using namespace std;
using namespace engine;

void JournalLog::record(const Registry &registry, int moves, int hints, int undos) {
    entries_.push_back(Snapshot{registry.cells(), moves, hints, undos});
    if (entries_.size() > 2048) entries_.erase(entries_.begin());
}

optional<Snapshot> JournalLog::pop() {
    if (entries_.empty()) return nullopt;
    Snapshot snapshot = entries_.back();
    entries_.pop_back();
    return snapshot;
}

void JournalLog::clear() { entries_.clear(); }

int JournalLog::size() const { return static_cast<int>(entries_.size()); }

bool JournalLog::empty() const { return entries_.empty(); }

const Snapshot *JournalLog::latest() const {
    if (entries_.empty()) return nullptr;
    return &entries_.back();
}
