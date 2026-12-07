"use strict";
// Bounded mutation journal storing before-images for newest-first replay.

const { restore } = require("./domain");

const MAX_ENTRIES = 256;

function createJournal(limit = MAX_ENTRIES) {
  const entries = [];
  let sequence = 0;

  function record(id, before) {
    entries.push({ sequence, id, before });
    sequence += 1;
    while (entries.length > limit) {
      entries.shift();
    }
  }

  function size() {
    return entries.length;
  }

  function latest() {
    return entries.length > 0 ? entries[entries.length - 1] : null;
  }

  function undo(repo, count) {
    let applied = 0;
    while (applied < count && entries.length > 0) {
      const entry = entries.pop();
      const piece = repo.get(entry.id);
      if (piece === null) {
        continue;
      }
      restore(piece, entry.before);
      applied += 1;
    }
    repo.recount();
    return applied;
  }

  function clear() {
    entries.length = 0;
    sequence = 0;
  }

  return { record, size, latest, undo, clear };
}

module.exports = { createJournal, MAX_ENTRIES };
