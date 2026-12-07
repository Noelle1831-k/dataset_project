"use strict";

const { DomainError } = require("./domain");

function createJournal() {
  // Entries are normalized command lines, replayable from an empty registry.
  const entries = [];

  function record(command, args) {
    const suffix = args.length > 0 ? " " + args.join(" ") : "";
    entries.push(command + suffix);
    return entries.length;
  }

  function size() {
    return entries.length;
  }

  function truncate(count) {
    if (count < 1 || count > entries.length) {
      throw new DomainError("ROLLBACK_RANGE");
    }
    entries.length -= count;
    return entries.length;
  }

  function snapshot() {
    return entries.slice();
  }

  function lastEntry() {
    return entries.length > 0 ? entries[entries.length - 1] : "";
  }

  function clear() {
    entries.length = 0;
  }

  return { record, size, truncate, snapshot, lastEntry, clear };
}

module.exports = { createJournal };
