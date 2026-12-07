#include "common.hpp"

using namespace std;

namespace engine {

JournalLog::JournalLog(size_t capacity) : capacity_(capacity) {}

void JournalLog::push(JournalKind kind, const string &ident, const Track &snapshot) {
    JournalEntry entry;
    entry.kind = kind;
    entry.ident = ident;
    entry.snapshot = snapshot;
    entries_.push_back(entry);
    while (entries_.size() > capacity_) {
        entries_.pop_front();
        dropped_ += 1;
    }
}

bool JournalLog::pop(JournalEntry &out) {
    if (entries_.empty()) {
        return false;
    }
    out = entries_.back();
    entries_.pop_back();
    return true;
}

bool JournalLog::empty() const {
    return entries_.empty();
}

size_t JournalLog::size() const {
    return entries_.size();
}

size_t JournalLog::dropped() const {
    return dropped_;
}

}  // namespace engine
