#include "common.hpp"

using namespace std;

namespace engine {

JournalLog::JournalLog(size_t limit) : limit_(limit) {}

void JournalLog::record(const string &kind, const Quest *before, const Quest *after) {
    if (before == nullptr && after == nullptr) {
        return;
    }
    Entry entry;
    entry.kind = kind;
    if (before != nullptr) {
        entry.hasBefore = true;
        entry.before = *before;
    }
    if (after != nullptr) {
        entry.hasAfter = true;
        entry.after = *after;
    }
    if (after != nullptr) {
        entry.qid = after->qid;
    } else {
        entry.qid = before->qid;
    }
    entries_.push_back(entry);
    if (entries_.size() > limit_) {
        entries_.erase(entries_.begin());
    }
}

size_t JournalLog::available() const {
    return entries_.size();
}

bool JournalLog::undoLast(Registry &registry) {
    if (entries_.empty()) {
        return false;
    }
    const Entry entry = entries_.back();
    entries_.pop_back();
    if (!entry.hasBefore) {
        registry.erase(entry.qid);
    } else {
        registry.put(entry.before);
    }
    return true;
}

}  // namespace engine
