"use strict";

function createJournal() {
  const snapshots = [];

  function record(registry) {
    snapshots.push(registry.snapshot());
  }

  function rollback(count) {
    const size = snapshots.length;
    if (!Number.isInteger(count) || count < 1 || count > size) {
      return { ok: false, error: "ERR HISTORY" };
    }
    const keep = size - count;
    const state = keep === 0 ? {} : snapshots[keep - 1];
    snapshots.splice(keep);
    return { ok: true, state };
  }

  function depth() {
    return snapshots.length;
  }

  function latest() {
    return snapshots.length ? snapshots[snapshots.length - 1] : {};
  }

  return { record, rollback, depth, latest };
}

function restoreInto(registry, state) {
  if (state === undefined || state === null) {
    registry.restore({});
    return false;
  }
  registry.restore(state);
  return true;
}

module.exports = { createJournal, restoreInto };
