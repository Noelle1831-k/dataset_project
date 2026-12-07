#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::clear() {
    snapshots_.clear();
}

size_t Journal::record(const Registry &registry, i64 sequence, i64 next_roll) {
    Snapshot snapshot;
    snapshot.ordered = registry.ordered;
    snapshot.players = registry.players;
    snapshot.next_player = registry.next_player;
    snapshot.sequence = sequence;
    snapshot.next_roll = next_roll;
    snapshots_.push_back(std::move(snapshot));
    return snapshots_.size();
}

Replay Journal::rollback(i64 count, Registry &registry) {
    Replay replay;
    while (replay.removed < count && !snapshots_.empty()) {
        Snapshot snapshot = snapshots_.back();
        snapshots_.pop_back();
        replay.sequence = snapshot.sequence;
        replay.next_roll = snapshot.next_roll;
        registry.restore(snapshot.ordered, snapshot.players,
                         snapshot.next_player, snapshot.sequence,
                         snapshot.next_roll);
        replay.removed += 1;
    }
    return replay;
}

size_t Journal::depth() const {
    return snapshots_.size();
}
