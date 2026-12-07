"use strict";

const MAX_SNAPSHOTS = 24;

function domainFail(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function createJournal(limit = MAX_SNAPSHOTS) {
  const entries = [];

  function record(registry) {
    if (entries.length >= limit) entries.shift();
    entries.push(registry.cloneState());
  }

  function rollback(steps, registry) {
    if (steps > entries.length) throw domainFail("EMPTY");
    const snapshot = entries[entries.length - steps];
    entries.splice(entries.length - steps, steps);
    registry.restoreState(snapshot);
    return entries.length;
  }

  function size() {
    return entries.length;
  }

  return { entries, record, rollback, size };
}

module.exports = { MAX_SNAPSHOTS, createJournal };
