#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const string& action, const string& ticket_id, const Ticket* before) {
    JournalEntry entry;
    entry.action = action;
    entry.ticket_id = ticket_id;
    if (before != nullptr) {
        entry.has_before = true;
        entry.before = *before;
    }
    entries_.push_back(entry);
}

size_t Journal::size() const {
    return entries_.size();
}

bool Journal::can_rewind(i64 steps) const {
    return steps > 0 && static_cast<size_t>(steps) <= entries_.size();
}

vector<JournalEntry> Journal::rewind(i64 steps) {
    vector<JournalEntry> removed;
    for (i64 index = 0; index < steps; ++index) {
        removed.push_back(entries_.back());
        entries_.pop_back();
    }
    return removed;
}

string Journal::last_action() const {
    return entries_.empty() ? "NONE" : entries_.back().action;
}
