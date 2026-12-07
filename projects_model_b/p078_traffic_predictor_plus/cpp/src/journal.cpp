#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void JournalLog::record(const string &kind, const string &sid,
                        const Segment *before, const Segment *after) {
    JournalEntry entry;
    entry.kind = kind;
    entry.sid = sid;
    entry.has_before = before != nullptr;
    entry.has_after = after != nullptr;
    if (before != nullptr) {
        entry.before = *before;
    }
    if (after != nullptr) {
        entry.after = *after;
    }
    entries_.push_back(entry);
}

size_t JournalLog::size() const {
    return entries_.size();
}

bool JournalLog::empty() const {
    return entries_.empty();
}

i64 JournalLog::rewind(Registry &repository, i64 count) {
    i64 reverted = 0;
    while (reverted < count && !entries_.empty()) {
        const JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.kind == "REGISTER") {
            if (repository.contains(entry.sid)) {
                repository.drop(entry.sid);
            }
        } else if (entry.has_before) {
            repository.restore(entry.before);
        }
        reverted += 1;
    }
    return reverted;
}

vector<string> JournalLog::kinds() const {
    vector<string> result;
    for (const JournalEntry &entry : entries_) {
        result.push_back(entry.kind);
    }
    return result;
}

}  // namespace engine
