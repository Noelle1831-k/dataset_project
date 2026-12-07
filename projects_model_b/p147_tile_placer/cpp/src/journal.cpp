#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(const Registry &registry, const string &action, const string &detail) {
    JournalEntry entry;
    entry.action = action;
    entry.detail = detail;
    entry.before = registry.snapshot();
    entries_.push_back(std::move(entry));
}

i64 JournalLog::count() const {
    return static_cast<i64>(entries_.size());
}

i64 JournalLog::rollback(Registry &registry, i64 steps) {
    if (steps < 0 || steps > count()) {
        throw CliError("RANGE");
    }
    i64 remaining = steps;
    while (remaining > 0) {
        Snapshot image = entries_.back().before;
        entries_.pop_back();
        registry.restore(image);
        --remaining;
    }
    registry.note_rollback();
    return steps;
}

string JournalLog::last_action() const {
    return entries_.empty() ? "NONE" : entries_.back().action;
}

void JournalLog::clear() {
    entries_.clear();
}
