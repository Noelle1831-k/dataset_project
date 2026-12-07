"use strict";

const MAX_ENTRIES = 512;

function createJournal() {
  const entries = [];
  let totalRecords = 0;

  function record(label, snapshot) {
    if (entries.length >= MAX_ENTRIES) {
      entries.shift();
    }
    entries.push({ label, snapshot });
    totalRecords += 1;
  }

  function depth() {
    return entries.length;
  }

  function undo(steps) {
    if (steps < 1 || steps > entries.length) {
      return null;
    }
    const index = entries.length - steps;
    const entry = entries[index];
    entries.splice(index, entries.length - index);
    return entry;
  }

  function lastLabel() {
    if (entries.length === 0) {
      return "";
    }
    return entries[entries.length - 1].label;
  }

  return {
    record,
    depth,
    undo,
    lastLabel,
    totalRecords: () => totalRecords,
  };
}

module.exports = { MAX_ENTRIES, createJournal };
