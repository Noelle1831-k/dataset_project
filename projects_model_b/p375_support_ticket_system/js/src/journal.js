"use strict";
// Transaction history used by rollback.
const { cloneTicket } = require("./domain");

function createJournal() {
  const entries = [];

  function record(action, ticketId, before) {
    entries.push({ action, ticketId, before: cloneTicket(before) });
  }
  function size() { return entries.length; }
  function canRewind(steps) { return steps > 0 && steps <= entries.length; }
  function lastAction() {
    return entries.length === 0 ? "NONE" : entries[entries.length - 1].action;
  }
  function rewind(steps) {
    const removed = [];
    for (let index = 0; index < steps; index += 1) {
      removed.push(entries.pop());
    }
    return removed;
  }
  function actions() { return entries.map((entry) => entry.action); }
  function clear() { entries.length = 0; }

  return { record, size, canRewind, lastAction, rewind, actions, clear };
}

module.exports = { createJournal };
