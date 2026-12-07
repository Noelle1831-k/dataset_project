#include "common.hpp"
using namespace std;
using namespace engine;

void JournalLog::record(const string &wid, const Workspace *before, const string &action) {
    JournalEntry entry{wid, before != nullptr, Workspace{"", "", 0, 0}, action};
    if (before != nullptr) {
        entry.before = *before;
    }
    entries_.push_back(entry);
}

size_t JournalLog::remaining() const {
    return entries_.size();
}

JournalEntry JournalLog::pop() {
    if (entries_.empty()) {
        throw ProtocolError("EMPTY");
    }
    JournalEntry entry = entries_.back();
    entries_.pop_back();
    return entry;
}

vector<JournalEntry> JournalLog::tail(size_t limit) const {
    if (limit == 0) {
        return {};
    }
    size_t start = entries_.size() > limit ? entries_.size() - limit : 0;
    vector<JournalEntry> output;
    for (size_t index = start; index < entries_.size(); ++index) {
        output.push_back(entries_[index]);
    }
    return output;
}

void JournalLog::clear() {
    entries_.clear();
}
