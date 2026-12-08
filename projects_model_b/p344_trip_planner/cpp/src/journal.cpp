#include "common.hpp"
using namespace std;
using namespace engine;

void JournalLog::record(bool had_before, const Route& before, const Route& after) {
    JournalEntry entry;
    entry.had_before = had_before;
    entry.before = before;
    entry.after = after;
    entries_.push_back(entry);
}

size_t JournalLog::size() const {
    return entries_.size();
}

i64 JournalLog::rollback(Registry& registry, i64 steps) {
    i64 done = 0;
    while (done < steps && !entries_.empty()) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.had_before) {
            registry.put(entry.before);
        } else {
            registry.remove(entry.after.id);
        }
        ++done;
    }
    return done;
}
