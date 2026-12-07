"use strict";

const { cloneCounters, clonePlayer } = require("./domain");

function createJournal() {
  const events = [];
  const snapshots = [];

  function record(message) {
    events.push(message);
  }

  function push(players, counters) {
    snapshots.push({
      players: players.map(clonePlayer),
      counters: cloneCounters(counters),
      logLen: events.length,
    });
  }

  function rewind(steps) {
    if (steps < 1 || steps > snapshots.length) {
      return null;
    }
    let snapshot = null;
    for (let count = 0; count < steps; count += 1) {
      snapshot = snapshots.pop();
    }
    events.length = snapshot.logLen;
    record("ROLLBACK steps=" + String(steps));
    return snapshot;
  }

  function historySize() {
    return events.length;
  }

  return { historySize, push, record, rewind };
}

module.exports = { createJournal };
