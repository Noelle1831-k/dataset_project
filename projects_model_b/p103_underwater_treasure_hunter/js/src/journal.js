// Transaction snapshots for deterministic rollback replay.
const { cloneState } = require("./domain");

function createJournal() {
  const entries = [];

  function clear() {
    entries.length = 0;
  }

  function record(state) {
    entries.push(cloneState(state));
    return entries.length;
  }

  function size() {
    return entries.length;
  }

  function restore(steps) {
    if (entries.length === 0) {
      return { target: null, error: "EMPTY" };
    }
    if (steps > entries.length) {
      return { target: null, error: "STEPS" };
    }
    let target = null;
    for (let i = 0; i < steps; i += 1) {
      target = entries.pop();
    }
    return { target, error: null };
  }

  return { clear, record, size, restore };
}

module.exports = { createJournal };
