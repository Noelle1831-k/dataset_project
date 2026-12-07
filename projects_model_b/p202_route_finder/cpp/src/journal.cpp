#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record_add(const Road& road) {
    append(JournalKind::Add, road);
}

void Journal::record_remove(const Road& road) {
    append(JournalKind::Remove, road);
}

void Journal::record_update(const Road& road) {
    append(JournalKind::Update, road);
}

void Journal::append(JournalKind kind, const Road& road) {
    if (entries_.size() >= 1024) entries_.erase(entries_.begin());
    JournalEntry entry;
    entry.kind = kind;
    entry.road = road;
    entries_.push_back(entry);
}

Status Journal::rewind(i64 count, vector<JournalEntry>& undone) {
    if (entries_.empty()) return Status::EmptyJournal;
    if (count > static_cast<i64>(entries_.size())) return Status::RollbackRange;
    for (i64 i = 0; i < count; ++i) {
        undone.push_back(entries_.back());
        entries_.pop_back();
    }
    return Status::Ok;
}

i64 Journal::size() const {
    return static_cast<i64>(entries_.size());
}
