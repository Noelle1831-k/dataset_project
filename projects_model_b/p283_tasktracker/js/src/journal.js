"use strict";

const { cloneTask, taskEnd } = require("./domain");

function createJournal() {
  const snapshots = [];

  function push(state) {
    snapshots.push(state.map((task) => cloneTask(task)));
  }

  function size() {
    return snapshots.length;
  }

  function rollback(amount) {
    if (amount < 1 || amount > snapshots.length) {
      return null;
    }
    const index = snapshots.length - amount;
    const state = snapshots[index];
    snapshots.splice(index, amount);
    return state;
  }

  return { push, size, rollback, snapshots };
}

module.exports = { createJournal };
