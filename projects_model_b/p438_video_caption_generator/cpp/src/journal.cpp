#include "common.hpp"
using namespace std;
using namespace engine;

void JournalLog::record(const JournalEntry& entry) {
    entries_.push_back(entry);
}

size_t JournalLog::depth() const {
    return entries_.size();
}

const JournalEntry* JournalLog::peek() const {
    if (entries_.empty()) return nullptr;
    return &entries_.back();
}

bool JournalLog::rollback(i64 steps,
                          const function<string(const JournalEntry&)>& inverse,
                          i64& applied, string& error) {
    if (steps < 0 || static_cast<size_t>(steps) > entries_.size()) {
        error = "RANGE";
        return false;
    }
    applied = 0;
    while (applied < steps) {
        const JournalEntry entry = entries_.back();
        entries_.pop_back();
        const string problem = inverse(entry);
        if (!problem.empty()) {
            error = problem;
            return false;
        }
        applied += 1;
    }
    error.clear();
    return true;
}

void JournalLog::clear() {
    entries_.clear();
}

const vector<JournalEntry>& JournalLog::entries() const {
    return entries_;
}
