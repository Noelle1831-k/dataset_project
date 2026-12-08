"use strict";

const JOURNAL_LIMIT = 512;

function createJournal(limit) {
  const snapshots = [];
  const capacity = limit === undefined ? JOURNAL_LIMIT : limit;
  let replays = 0;

  function record(snapshot) {
    if (snapshots.length >= capacity) {
      snapshots.shift();
    }
    snapshots.push(snapshot);
  }

  function depth() {
    return snapshots.length;
  }

  function replay(registry, steps) {
    if (steps < 1 || steps > snapshots.length) {
      return false;
    }
    let remaining = steps;
    while (remaining > 0) {
      registry.restore(snapshots.pop());
      replays += 1;
      remaining -= 1;
    }
    return true;
  }

  function replayCount() {
    return replays;
  }

  return { record, depth, replay, replayCount };
}

module.exports = { createJournal };
