"use strict";

const { ProtocolError } = require("./lexer");
const { MAX_SNAPSHOTS, copyRows, ST_ARG, ST_RANGE } = require("./domain");

function createJournal() {
  const history = new Map();

  function record(dataset, operation) {
    let snapshots = history.get(dataset.id);
    if (snapshots === undefined) {
      snapshots = [];
      history.set(dataset.id, snapshots);
    }
    snapshots.push({
      rows: copyRows(dataset.rows),
      version: dataset.version,
      operation,
    });
    while (snapshots.length > MAX_SNAPSHOTS) snapshots.shift();
  }

  function depth(ident) {
    const snapshots = history.get(ident);
    return snapshots === undefined ? 0 : snapshots.length;
  }

  function rollback(dataset, steps) {
    const snapshots = history.get(dataset.id) || [];
    if (steps < 0 || steps > MAX_SNAPSHOTS) throw new ProtocolError(ST_ARG);
    if (steps > snapshots.length) throw new ProtocolError(ST_RANGE);
    if (steps === 0) return dataset.version;
    const target = snapshots.length - steps;
    const snapshot = snapshots[target];
    dataset.rows = copyRows(snapshot.rows);
    dataset.version = snapshot.version;
    snapshots.splice(target, steps);
    return dataset.version;
  }

  return { record, depth, rollback };
}

module.exports = { createJournal };
