"use strict";

function createJournal() {
  const snapshots = [];

  function record(snapshot) {
    snapshots.push(Object.assign({}, snapshot));
  }

  function empty() {
    return snapshots.length === 0;
  }

  function size() {
    return snapshots.length;
  }

  function latest() {
    return snapshots.length > 0 ? snapshots[snapshots.length - 1] : null;
  }

  function rewind(count) {
    const actual = Math.min(count, snapshots.length);
    if (actual <= 0) {
      return { actual: 0, snapshot: null };
    }
    const target = snapshots[snapshots.length - actual];
    snapshots.splice(snapshots.length - actual, actual);
    return { actual, snapshot: target };
  }

  return { record, empty, size, latest, rewind };
}

module.exports = { createJournal };
