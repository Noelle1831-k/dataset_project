"use strict";

const MAX_SNAPSHOTS = 128;

class JournalError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createJournal(registry) {
  const snapshots = [registry.exportState()];
  const journal = {};

  journal.capture = function capture() {
    snapshots.push(registry.exportState());
    while (snapshots.length > MAX_SNAPSHOTS) {
      snapshots.shift();
    }
  };

  journal.history = function history() {
    return snapshots.length - 1;
  };

  journal.rollback = function rollback(steps) {
    const available = journal.history();
    if (available === 0) {
      throw new JournalError("EMPTY");
    }
    if (steps < 1 || steps > available) {
      throw new JournalError("RANGE");
    }
    for (let index = 0; index < steps; index += 1) {
      snapshots.pop();
    }
    registry.loadState(snapshots[snapshots.length - 1]);
    return available - steps;
  };

  return journal;
}

module.exports = { MAX_SNAPSHOTS, JournalError, createJournal };
