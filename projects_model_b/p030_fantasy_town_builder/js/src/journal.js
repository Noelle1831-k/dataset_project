"use strict";

const LIMIT = 64;

function cloneBuilding(item) {
  return Object.assign({}, item);
}

function createJournal() {
  const records = [];

  function clear() {
    records.length = 0;
  }

  function capture(operation, state, buildings) {
    records.push({
      operation,
      state: Object.assign({}, state),
      buildings: buildings.map(cloneBuilding),
    });
    if (records.length > LIMIT) records.shift();
  }

  function depth() {
    return records.length;
  }

  function undo(steps) {
    if (steps <= 0 || steps > records.length) return null;
    const index = records.length - steps;
    const snapshot = records[index];
    records.splice(index, records.length - index);
    return {
      operation: snapshot.operation,
      state: Object.assign({}, snapshot.state),
      buildings: snapshot.buildings.map(cloneBuilding),
    };
  }

  function lastOperation() {
    return records.length === 0 ? "none" : records[records.length - 1].operation;
  }

  return { clear, capture, depth, undo, lastOperation };
}

module.exports = { createJournal };
