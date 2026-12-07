"use strict";

const { cloneState } = require("./domain");

const MAX_HISTORY = 80;

function createJournal() {
  let snapshots = [];
  let entries = [];
  let seq = 0;

  function reset(state) {
    snapshots = [cloneState(state)];
    entries = [];
    seq = 0;
  }

  function record(state, command, note) {
    seq += 1;
    entries.push({ seq, tick: state.tick, command, note });
    snapshots.push(cloneState(state));
    if (snapshots.length > MAX_HISTORY) {
      snapshots.shift();
      entries.shift();
    }
  }

  function depth() {
    return Math.max(0, snapshots.length - 1);
  }

  function rollback(steps) {
    if (steps < 1 || steps > depth()) {
      return { state: null, error: "ROLLBACK_RANGE", tick: 0 };
    }
    const keep = snapshots.length - 1 - steps;
    const restored = cloneState(snapshots[keep]);
    snapshots = snapshots.slice(0, keep + 1);
    entries = entries.slice(0, keep);
    seq = entries.length;
    return { state: restored, error: null, tick: restored.tick };
  }

  function historyRows(limit) {
    let rows = entries.map((item) => ({ ...item }));
    if (limit !== null && limit !== undefined && limit < rows.length) {
      rows = rows.slice(rows.length - limit);
    }
    return rows;
  }

  return { reset, record, depth, rollback, historyRows, get seq() { return seq; } };
}

module.exports = { createJournal, MAX_HISTORY };
