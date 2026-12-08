"use strict";

function createJournal() {
  const entries = [];

  function recordCreate(eid) {
    entries.push({ kind: "create", eid, snapshot: null, latencySize: 0 });
  }

  function recordAnswer(eid, snapshot, latencySize) {
    entries.push({ kind: "answer", eid, snapshot, latencySize });
  }

  function length() {
    return entries.length;
  }

  function lastKind() {
    if (entries.length === 0) {
      return "none";
    }
    return entries[entries.length - 1].kind;
  }

  function replayRollback(registry, steps) {
    for (let i = 0; i < steps; i += 1) {
      const entry = entries.pop();
      if (entry.kind === "create") {
        registry.remove(entry.eid);
        continue;
      }
      registry.truncateLatency(entry.latencySize);
      registry.restore(Object.assign({}, entry.snapshot));
    }
    return steps;
  }

  return { recordCreate, recordAnswer, length, lastKind, replayRollback };
}

module.exports = { createJournal };
