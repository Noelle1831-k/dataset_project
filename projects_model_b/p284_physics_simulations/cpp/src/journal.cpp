#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const vector<Body> &bodies, const Meta &meta) {
    entries_.push_back(JournalEntry{bodies, meta});
    if (entries_.size() > static_cast<size_t>(HISTORY_LIMIT)) entries_.pop_front();
}

JournalEntry Journal::rewind(i64 count) {
    if (count < 1 || count > HISTORY_LIMIT)
        fail(Status::BadArg, "bad rollback count");
    i64 length = static_cast<i64>(entries_.size());
    if (count > length) fail(Status::Empty, "journal empty");
    i64 index = length - count;
    JournalEntry entry = entries_[static_cast<size_t>(index)];
    while (static_cast<i64>(entries_.size()) > index) entries_.pop_back();
    return entry;
}

i64 Journal::size() const {
    return static_cast<i64>(entries_.size());
}
