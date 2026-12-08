#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void JournalLog::record(const std::string &kind, const std::string &sid, bool has_snapshot,
                        const Snippet &snapshot) {
    JournalEntry entry;
    entry.kind = kind;
    entry.sid = sid;
    entry.has_snapshot = has_snapshot;
    if (has_snapshot) {
        entry.snapshot = snapshot;
    }
    entries_.push_back(entry);
    while (static_cast<int>(entries_.size()) > JOURNAL_MAX) {
        entries_.pop_front();
    }
}

int JournalLog::depth() const { return static_cast<int>(entries_.size()); }

bool JournalLog::empty() const { return entries_.empty(); }

bool JournalLog::pop(JournalEntry &out) {
    if (entries_.empty()) {
        return false;
    }
    out = entries_.back();
    entries_.pop_back();
    return true;
}

} // namespace engine
