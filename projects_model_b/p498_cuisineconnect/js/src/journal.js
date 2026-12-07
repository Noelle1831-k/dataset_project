"use strict";
const { DomainError } = require("./domain");
function copyState(state) {
  return { dishes: { ...state.dishes }, orders: { ...state.orders } };
}
function createJournal(limit = 50) {
  let entries = [];
  return {
    record(label, state) {
      entries.push({ label, state: copyState(state) });
      if (entries.length > limit) entries = entries.slice(entries.length - limit);
    },
    size() { return entries.length; },
    labels() { return entries.map((entry) => entry.label); },
    rollback(steps) {
      if (steps < 1 || steps > 9) throw new DomainError("BAD_RANGE");
      if (entries.length === 0) throw new DomainError("EMPTY_JOURNAL");
      if (steps > entries.length) throw new DomainError("ROLLBACK_RANGE");
      const index = entries.length - steps;
      const entry = entries[index];
      entries = entries.slice(0, index);
      return { label: entry.label, state: copyState(entry.state) };
    },
  };
}
module.exports = { createJournal };
