"use strict";

const { cloneRows } = require("./domain");

function createJournal(capacity = 64) {
  const snapshots = [];
  const history = [];

  function record(rows, label) {
    snapshots.push(cloneRows(rows));
    history.push(label);
    if (snapshots.length > capacity) {
      snapshots.shift();
      history.shift();
    }
  }

  function isEmpty() {
    return snapshots.length === 0;
  }

  function depth() {
    return snapshots.length;
  }

  function rewind(steps) {
    const actual = Math.min(steps, snapshots.length);
    let restored = [];
    for (let index = 0; index < actual; index += 1) {
      restored = snapshots.pop();
      history.pop();
    }
    return { actual, rows: restored };
  }

  return { record, isEmpty, depth, rewind };
}

module.exports = { createJournal };
