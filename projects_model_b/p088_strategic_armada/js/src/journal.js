"use strict";

function cloneState(state) {
  return { ships: state.ships.map((ship) => ({ ...ship })), funds: state.funds,
    fuel: state.fuel, turn: state.turn };
}

function createJournal() {
  const entries = [];
  return {
    record(snapshot, label) {
      entries.push({ label, state: cloneState(snapshot) });
    },
    size() {
      return entries.length;
    },
    rewind(steps, apply) {
      const actual = Math.min(steps, entries.length);
      if (actual === 0) return 0;
      const chosen = cloneState(entries[entries.length - actual].state);
      entries.splice(entries.length - actual, actual);
      apply(chosen);
      return actual;
    },
  };
}

module.exports = { createJournal, cloneState };
