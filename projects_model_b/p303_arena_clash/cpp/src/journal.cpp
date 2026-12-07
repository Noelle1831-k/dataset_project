#include "common.hpp"

namespace engine {

void JournalLog::record(const std::string& message) {
    events_.push_back(message);
}

void JournalLog::push(const std::vector<Player>& players,
                      const Counters& counters) {
    Snapshot snapshot;
    snapshot.players = players;
    snapshot.counters = counters;
    snapshot.log_len = events_.size();
    snapshots_.push_back(std::move(snapshot));
}

std::optional<Snapshot> JournalLog::rewind(int steps) {
    if (steps < 1 || static_cast<std::size_t>(steps) > snapshots_.size()) {
        return std::nullopt;
    }

    Snapshot snapshot;
    for (int step = 0; step < steps; ++step) {
        snapshot = std::move(snapshots_.back());
        snapshots_.pop_back();
    }

    events_.resize(snapshot.log_len);
    record("ROLLBACK steps=" + std::to_string(steps));
    return snapshot;
}

std::size_t JournalLog::history_size() const {
    return events_.size();
}

}  // namespace engine
