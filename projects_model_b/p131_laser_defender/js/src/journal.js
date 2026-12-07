"use strict";
// Snapshot stack and bounded transaction log.

const { MAX_SNAPSHOTS } = require("./domain");

function createJournal() {
  const snapshots = [];
  const notes = [];

  function push(snapshot) {
    snapshots.push(snapshot);
    if (snapshots.length > MAX_SNAPSHOTS) snapshots.shift();
  }

  function rollback(state, count) {
    if (snapshots.length === 0) return { state: null, actual: 0 };
    const actual = Math.min(count, snapshots.length);
    let restored = state;
    for (let step = 0; step < actual; step += 1) restored = snapshots.pop();
    restored.undoOps += 1;
    note(`UNDO steps=${actual}`);
    return { state: restored, actual };
  }

  function note(text) {
    notes.push(text);
    if (notes.length > 40) notes.shift();
  }

  function recent(limit = 4) {
    if (notes.length === 0) return ["LOG entries=0"];
    return notes.slice(-limit).map((item) => "LOG entry=" + item);
  }

  return { push, rollback, note, recent };
}

module.exports = { createJournal };
