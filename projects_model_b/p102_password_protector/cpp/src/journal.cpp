#include "../src/common.hpp"

using namespace std;
using namespace engine;

void JournalLog::capture(const string& kind, const string& ident,
                         const Record* previous) {
    Entry entry;
    entry.kind = kind;
    entry.ident = ident;
    entry.had_previous = previous != nullptr;
    if (previous != nullptr) {
        entry.previous = *previous;
    }
    entries_.push_back(entry);
}

size_t JournalLog::size() const {
    return entries_.size();
}

i64 JournalLog::rollback(Registry& registry, i64 steps) {
    if (steps < 1 || static_cast<size_t>(steps) > entries_.size()) {
        fail("EMPTY");
    }
    i64 done = 0;
    while (done < steps) {
        Entry entry = entries_.back();
        entries_.pop_back();
        if (entry.had_previous) {
            registry.put(entry.previous);
        } else {
            registry.erase(entry.ident);
        }
        done += 1;
    }
    return done;
}
