"use strict";

function createJournal() {
  const snapshots = [];

  function clear() {
    snapshots.length = 0;
  }

  function record(registry, sequence, nextRoll) {
    const state = registry.state;
    snapshots.push({
      ordered: state.ordered.slice(),
      players: { ...state.players },
      nextPlayer: state.nextPlayer,
      sequence,
      nextRoll,
    });
    return snapshots.length;
  }

  function rollback(count, registry) {
    let removed = 0;
    let sequence = 0;
    let nextRoll = 1;
    while (removed < count && snapshots.length > 0) {
      const snapshot = snapshots.pop();
      sequence = snapshot.sequence;
      nextRoll = snapshot.nextRoll;
      registry.restore(
        snapshot.ordered,
        snapshot.players,
        snapshot.nextPlayer,
        sequence,
        nextRoll,
      );
      removed += 1;
    }
    return { removed, sequence, nextRoll };
  }

  return {
    clear, record, rollback,
    depth: () => snapshots.length,
  };
}

module.exports = { createJournal };
