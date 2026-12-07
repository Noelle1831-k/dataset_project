"use strict";

const { cloneRecord } = require("./domain");

function createJournal() {
  const entries = [];
  let replays = 0;

  function push(kind, rid, before, after) {
    entries.push({
      kind,
      rid,
      before: cloneRecord(before),
      after: cloneRecord(after),
    });
  }

  function depth() {
    return entries.length;
  }

  function invert(registry, entry) {
    if (entry.kind === "REGISTER") return registry.remove(entry.rid) !== null;
    if (entry.kind === "UPDATE") {
      if (entry.before === null) return false;
      return registry.replace(cloneRecord(entry.before));
    }
    if (entry.kind === "REMOVE") {
      if (entry.before === null) return false;
      return registry.add(cloneRecord(entry.before));
    }
    return false;
  }

  function rollback(registry, limit) {
    let applied = 0;
    while (applied < limit && entries.length > 0) {
      const entry = entries.pop();
      if (invert(registry, entry)) applied += 1;
    }
    replays += applied;
    return applied;
  }

  function describe() {
    const tail = entries.slice(-3).map((entry) => entry.kind);
    return entries.length + ":" + (tail.length ? tail.join(",") : "-");
  }

  function kinds() {
    return entries.map((entry) => entry.kind);
  }

  return { push, depth, rollback, describe, kinds };
}

module.exports = { createJournal };
