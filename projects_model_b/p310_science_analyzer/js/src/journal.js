"use strict";

function createJournal() {
  const entries = [];

  function length() {
    return entries.length;
  }

  function recordRegister(sample) {
    entries.push({ kind: "register", current: sample, previous: undefined });
  }

  function recordUpdate(previous, current) {
    entries.push({ kind: "update", current, previous });
  }

  function recordRemove(sample) {
    entries.push({ kind: "remove", current: sample, previous: undefined });
  }

  function peek() {
    return entries.length === 0 ? undefined : entries[entries.length - 1];
  }

  function replayUndo(count, registry) {
    let undone = 0;
    while (undone < count && entries.length > 0) {
      const entry = entries.pop();
      if (entry.kind === "register") {
        registry.remove(entry.current.sampleId);
      } else if (entry.kind === "update") {
        registry.replace(entry.previous);
      } else if (entry.kind === "remove") {
        registry.add(entry.current);
      }
      undone += 1;
    }
    return undone;
  }

  return { length, recordRegister, recordUpdate, recordRemove, peek, replayUndo };
}

module.exports = { createJournal };
