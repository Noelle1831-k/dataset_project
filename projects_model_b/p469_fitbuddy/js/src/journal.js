"use strict";

const { InputError } = require("./lexer");

function snapshot(value) {
  if (value === null) {
    return null;
  }
  return JSON.parse(JSON.stringify(value));
}

function createJournal() {
  const entries = [];

  function record(kind, uid, before) {
    entries.push({ kind, uid, before: snapshot(before) });
  }

  function size() {
    return entries.length;
  }

  function rollback(registry, requested) {
    if (entries.length === 0) {
      throw new InputError("EMPTY", "journal");
    }
    const applied = Math.min(requested, entries.length);
    for (let step = 0; step < applied; step += 1) {
      const entry = entries.pop();
      if (entry.before === null) {
        registry.remove(entry.uid);
      } else {
        registry.put(entry.before);
      }
    }
    return applied;
  }

  return { entries, record, size, rollback };
}

module.exports = { createJournal };
