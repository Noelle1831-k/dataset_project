"use strict";

const { DomainError } = require("./domain");

function createJournal() {
  const entries = [];

  function recordRegister(sid) {
    entries.push({ kind: "register", sid, snapshot: null });
  }

  function recordLog(snapshot) {
    entries.push({ kind: "log", sid: snapshot.sid, snapshot });
  }

  function recordRemove(snapshot) {
    entries.push({ kind: "remove", sid: snapshot.sid, snapshot });
  }

  function size() {
    return entries.length;
  }

  function undo(registry, steps) {
    if (entries.length === 0) {
      throw new DomainError("EMPTY");
    }
    if (steps < 0 || steps > entries.length) {
      throw new DomainError("RANGE");
    }
    let undone = 0;
    while (undone < steps) {
      const entry = entries.pop();
      if (entry.kind === "register") {
        if (registry.get(entry.sid) !== undefined) {
          registry.remove(entry.sid);
        }
      } else if (entry.kind === "log") {
        registry.restore(entry.snapshot);
      } else if (entry.kind === "remove") {
        registry.restore(entry.snapshot);
      }
      undone += 1;
    }
    return undone;
  }

  return { recordRegister, recordLog, recordRemove, size, undo };
}

module.exports = { createJournal };
