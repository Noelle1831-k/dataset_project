#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(const string& operation, const string& asset_id,
                        bool has_before, const Asset& before) {
    JournalEntry entry;
    entry.operation = operation;
    entry.asset_id = asset_id;
    entry.has_before = has_before;
    entry.before = before;
    entries_.push_back(entry);
}

bool JournalLog::pop(JournalEntry& entry) {
    if (entries_.empty()) {
        return false;
    }
    entry = entries_.back();
    entries_.pop_back();
    return true;
}

size_t JournalLog::size() const {
    return entries_.size();
}

bool JournalLog::empty() const {
    return entries_.empty();
}

string JournalLog::lastOperation() const {
    return entries_.empty() ? "" : entries_.back().operation;
}
