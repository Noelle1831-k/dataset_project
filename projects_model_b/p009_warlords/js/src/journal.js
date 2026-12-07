"use strict";
// Snapshot journal for reverse-order mutation replay.
const { restoreWarlord, snapshotOf } = require("./domain");
const JOURNAL_LIMIT = 1024;

function createJournal(limit = JOURNAL_LIMIT) {
  const entries = [];

  function push(entry) {
    if (entries.length >= limit) {
      entries.shift();
    }
    entries.push(entry);
  }

  function recordRegister(ident) {
    push({ kind: "REGISTER", ident });
  }

  function recordSingle(entity) {
    push({ kind: "SINGLE", before: snapshotOf(entity) });
  }

  function recordPair(first, second) {
    push({
      kind: "PAIR", first: snapshotOf(first), second: snapshotOf(second),
    });
  }

  function size() {
    return entries.length;
  }

  function replay(registry, steps) {
    for (let index = 0; index < steps; index += 1) {
      const entry = entries.pop();
      if (entry.kind === "REGISTER") {
        registry.remove(entry.ident);
      } else if (entry.kind === "SINGLE") {
        registry.replace(restoreWarlord(entry.before));
      } else {
        registry.replace(restoreWarlord(entry.first));
        registry.replace(restoreWarlord(entry.second));
      }
    }
    return steps;
  }

  return { recordRegister, recordSingle, recordPair, size, replay };
}

module.exports = { JOURNAL_LIMIT, createJournal };
