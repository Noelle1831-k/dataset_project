#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(const string &action, const string &rid,
                        const Route *before) {
    JournalEntry entry;
    entry.action = action;
    entry.rid = rid;
    entry.has_before = before != nullptr;
    if (before != nullptr) {
        entry.before = *before;
    }
    entries_.push_back(entry);
}

size_t JournalLog::depth() const {
    return entries_.size();
}

i64 JournalLog::rollback(i64 steps, RouteRegistry &registry) {
    if (steps < 0 || static_cast<size_t>(steps) > entries_.size()) {
        throw CliError("RANGE");
    }
    for (i64 index = 0; index < steps; ++index) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.has_before) {
            registry.put(entry.before);
        } else {
            registry.remove(entry.rid);
        }
    }
    return steps;
}
