#include "common.hpp"
using namespace std;
using namespace engine;

void engine::Journal::capture(const Repository& repository,
                              const string& operation) {
    Entry entry;
    entry.seq = ++seq_;
    entry.operation = operation;
    entry.snapshot = repository.snapshot();
    entries_.push_back(entry);
    if (entries_.size() > MAX_JOURNAL) {
        entries_.pop_front();
    }
}

Status engine::Journal::rollback(Repository& repository, i64 steps,
                                 i64& restored_steps, i64& sequence,
                                 i64& records) {
    if (steps < 1 || static_cast<size_t>(steps) > entries_.size()) {
        return Status::NoHistory;
    }
    const size_t index = entries_.size() - static_cast<size_t>(steps);
    repository.restore(entries_[index].snapshot);
    entries_.erase(entries_.begin() + static_cast<ptrdiff_t>(index), entries_.end());
    restored_steps = steps;
    sequence = seq_;
    records = static_cast<i64>(repository.count());
    return Status::Ok;
}

size_t engine::Journal::depth() const {
    return entries_.size();
}

void engine::journal_capture(Journal& journal, const Repository& repository,
                             const string& operation) {
    journal.capture(repository, operation);
}

Status engine::journal_rollback(Journal& journal, Repository& repository,
                                i64 steps, i64& restored_steps,
                                i64& sequence, i64& records) {
    return journal.rollback(repository, steps, restored_steps, sequence, records);
}

