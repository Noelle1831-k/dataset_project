#include "common.hpp"
using namespace std;
using namespace engine;

constexpr size_t MAX_HISTORY = 64;

i64 JournalLog::capture(Repository snapshot, const string &label) {
    i64 prior = revision_;
    entries_.push_back(JournalEntry{std::move(snapshot), prior, label});
    if (entries_.size() > MAX_HISTORY) entries_.pop_front();
    revision_ += 1;
    return prior;
}

size_t JournalLog::available() const {
    return entries_.size();
}

RollbackOutcome JournalLog::rollback(Repository &repository, int steps) {
    if (entries_.empty()) throw EngineError(Status::Empty, "rollback history");
    int restored = min(steps, static_cast<int>(entries_.size()));
    const JournalEntry &chosen = entries_[entries_.size() - static_cast<size_t>(restored)];
    repository.restore(chosen.snapshot);
    entries_.erase(entries_.end() - restored, entries_.end());
    revision_ += 1;
    return RollbackOutcome{restored, revision_};
}

i64 JournalLog::revision() const {
    return revision_;
}
