"use strict";

const ADD = "ADD";
const EDIT = "EDIT";
const DELETE = "DELETE";

function createHistoryEntry(kind, note) {
  return { kind, note };
}

function createJournal() {
  const entries = [];

  function record(kind, note) {
    entries.push(createHistoryEntry(kind, note));
  }

  function size() {
    return entries.length;
  }

  function canReplay(steps) {
    return steps > 0 && steps <= entries.length;
  }

  function pop() {
    if (!entries.length) {
      return undefined;
    }
    return entries.pop();
  }

  function lastKind() {
    return entries.length ? entries[entries.length - 1].kind : undefined;
  }

  function clear() {
    entries.length = 0;
  }

  return { record, size, canReplay, pop, lastKind, clear };
}

module.exports = { ADD, EDIT, DELETE, createHistoryEntry, createJournal };
