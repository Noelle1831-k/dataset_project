#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(const string& kind, const string& rid,
                        const Recipe* before, int revisionBefore) {
    JournalEntry entry;
    entry.kind = kind;
    entry.rid = rid;
    entry.revisionBefore = revisionBefore;
    if (before != nullptr) {
        entry.hasBefore = true;
        entry.before = cloneRecipe(*before);
    }
    entries_.push_back(entry);
}

size_t JournalLog::depth() const {
    return entries_.size();
}

bool JournalLog::canRollback(int steps) const {
    return steps >= 1 && static_cast<size_t>(steps) <= entries_.size();
}

JournalEntry JournalLog::pop() {
    JournalEntry entry = entries_.back();
    entries_.pop_back();
    return entry;
}

optional<string> JournalLog::peekKind() const {
    if (entries_.empty()) {
        return nullopt;
    }
    return entries_.back().kind;
}

void JournalLog::clear() {
    entries_.clear();
}

vector<string> JournalLog::kinds() const {
    vector<string> result;
    for (const JournalEntry& entry : entries_) {
        result.push_back(entry.kind);
    }
    return result;
}
