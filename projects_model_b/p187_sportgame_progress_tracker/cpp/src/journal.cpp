#include "common.hpp"

using namespace std;
using namespace engine;

size_t JournalLog::depth() const {
    return entries_.size();
}

bool JournalLog::empty() const {
    return entries_.empty();
}

void JournalLog::record(const JournalEntry &entry) {
    entries_.push_back(entry);
}

bool JournalLog::pop(JournalEntry &out) {
    if (entries_.empty()) {
        return false;
    }
    out = entries_.back();
    entries_.pop_back();
    return true;
}

vector<JournalEntry> JournalLog::replayPayloads() const {
    vector<JournalEntry> history;
    history.reserve(entries_.size());
    for (const JournalEntry &entry : entries_) {
        history.push_back(entry);
    }
    return history;
}
