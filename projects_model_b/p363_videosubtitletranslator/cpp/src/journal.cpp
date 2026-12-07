#include "common.hpp"

using namespace std;
using namespace engine;

i64 JournalLog::size() const {
    return static_cast<i64>(entries_.size());
}

void JournalLog::record_create(const string& pid) {
    Entry entry;
    entry.created = true;
    entry.pid = pid;
    entries_.push_back(entry);
}

void JournalLog::record_mutation(const string& pid, const Snapshot& snap) {
    Entry entry;
    entry.created = false;
    entry.pid = pid;
    entry.snap = snap;
    entries_.push_back(entry);
}

i64 JournalLog::undo(Registry& registry, i64 n) {
    for (i64 step = 0; step < n; ++step) {
        Entry entry = entries_.back();
        entries_.pop_back();
        Project* project = registry.get(entry.pid);
        if (entry.created) {
            if (project != nullptr) registry.remove(entry.pid);
        } else if (project != nullptr) {
            restore_from(*project, entry.snap);
        }
    }
    return n;
}

void JournalLog::clear() {
    entries_.clear();
}
