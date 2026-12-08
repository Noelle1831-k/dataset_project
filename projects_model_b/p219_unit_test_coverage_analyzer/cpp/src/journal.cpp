#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
constexpr size_t JOURNAL_LIMIT = 10000;
using Snapshot = std::unordered_map<std::string, CoverageUnit>;

void journal_drop_oldest(std::deque<Snapshot> &history) {
    if (!history.empty()) {
        history.pop_front();
    }
}

void journal_trim(std::deque<Snapshot> &history, size_t keep) {
    while (history.size() > keep) {
        history.pop_back();
    }
}

size_t journal_remaining(const std::deque<Snapshot> &history, i64 steps) {
    return history.size() - static_cast<size_t>(steps);
}
}

void engine::JournalLog::record(const Registry &registry) {
    if (snapshots_.size() >= JOURNAL_LIMIT) {
        journal_drop_oldest(snapshots_);
    }
    snapshots_.push_back(registry.snapshot());
}

size_t engine::JournalLog::depth() const {
    return snapshots_.size();
}

size_t engine::JournalLog::rollback(Registry &registry, i64 steps) {
    if (steps <= 0) {
        throw ProtocolError("RANGE");
    }
    if (static_cast<size_t>(steps) > snapshots_.size()) {
        throw ProtocolError("NO_HISTORY");
    }
    const size_t remaining = journal_remaining(snapshots_, steps);
    const auto state = snapshots_[remaining];
    registry.restore(state);
    journal_trim(snapshots_, remaining);
    return snapshots_.size();
}

void engine::journal_append(JournalLog &journal, const Registry &registry) {
    journal.record(registry);
}

std::size_t engine::journal_history_depth(const JournalLog &journal) {
    return journal.depth();
}

std::size_t engine::journal_rewind(JournalLog &journal, Registry &registry, i64 steps) {
    return journal.rollback(registry, steps);
}
