"use strict";

const { E_RANGE, E_STATE } = require("./ops");

function createJournal() {
  let snapshots = [];

  function reset(engine) {
    snapshots = [engine.snapshot()];
  }

  function record(engine) {
    snapshots.push(engine.snapshot());
  }

  function historySize() {
    return snapshots.length === 0 ? 0 : snapshots.length - 1;
  }

  function rollback(engine, steps) {
    if (steps < 1 || steps >= snapshots.length) return { ok: false, code: E_RANGE };
    const target = snapshots.length - steps - 1;
    engine.restore(snapshots[target]);
    snapshots = snapshots.slice(0, target + 1);
    return { ok: true, code: null };
  }

  function guard() {
    return snapshots.length === 0 ? E_STATE : null;
  }

  return { reset, record, historySize, rollback, guard };
}

module.exports = { createJournal };
