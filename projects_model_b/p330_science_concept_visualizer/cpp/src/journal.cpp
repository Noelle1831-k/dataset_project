#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const string &kind, const string &concept_id,
                     const Concept *before) {
    JournalEntry entry;
    entry.kind = kind;
    entry.concept_id = concept_id;
    entry.has_before = before != nullptr;
    if (before != nullptr) entry.before = *before;
    entries_.push_back(entry);
}

size_t Journal::size() const {
    return entries_.size();
}

bool Journal::is_empty() const {
    return entries_.empty();
}

bool Journal::pop_last(JournalEntry &entry) {
    if (entries_.empty()) return false;
    entry = entries_.back();
    entries_.pop_back();
    return true;
}

void Journal::clear() {
    entries_.clear();
}

vector<string> Journal::kinds() const {
    vector<string> result;
    for (const JournalEntry &entry : entries_) result.push_back(entry.kind);
    return result;
}
