"use strict";

const { cloneUnit } = require("./domain");

function createJournal(capacity = 64) {
  const snapshots = [];

  function clear() {
    snapshots.length = 0;
  }

  function record(tick, units) {
    if (snapshots.length >= capacity) snapshots.shift();
    const copies = Object.fromEntries(Object.entries(units).map(([uid, unit]) => [uid, cloneUnit(unit)]));
    snapshots.push({ tick, units: copies });
  }

  function undo() {
    return snapshots.length === 0 ? null : snapshots.pop();
  }

  function depth() {
    return snapshots.length;
  }

  return { clear, record, undo, depth };
}

module.exports = { createJournal };
