"use strict";

// Snapshot journal and monotonic state revision management.
function createJournal() {
  const snapshots = [];
  let revision = 0;
  let replayed = 0;

  function depth() {
    return snapshots.length;
  }

  function revisionValue() {
    return revision;
  }

  function bump() {
    revision += 1;
    return revision;
  }

  function record(snapshot) {
    snapshots.push(new Map(snapshot));
  }

  function rewind(steps) {
    let target = null;
    for (let index = 0; index < steps; index += 1) target = snapshots.pop();
    replayed += steps;
    return target;
  }

  function historyRows() {
    return [`history depth=${depth()} revision=${revision} replayed=${replayed}`];
  }

  return { depth, revision: revisionValue, bump, record, rewind, historyRows };
}

module.exports = { createJournal };
