"use strict";

const { clonePhoto } = require("./domain");

const MAX_JOURNAL = 1024;

function createJournal() {
  const entries = [];

  function record(id, snapshot) {
    if (entries.length >= MAX_JOURNAL) entries.shift();
    entries.push({ id, snapshot });
  }

  function pending(id) {
    return entries.reduce((total, item) => total + (item.id === id ? 1 : 0), 0);
  }

  function rollback(id, steps, registry) {
    let applied = 0;
    while (applied < steps) {
      let index = -1;
      for (let cursor = entries.length - 1; cursor >= 0; cursor -= 1) {
        if (entries[cursor].id === id) {
          index = cursor;
          break;
        }
      }
      if (index < 0) break;
      const snapshot = entries[index].snapshot;
      entries.splice(index, 1);
      if (snapshot === null) registry.remove(id);
      else registry.put(clonePhoto(snapshot));
      applied += 1;
    }
    return { applied, remaining: pending(id) };
  }

  return { record, pending, rollback, depth: () => entries.length };
}

module.exports = { createJournal };
