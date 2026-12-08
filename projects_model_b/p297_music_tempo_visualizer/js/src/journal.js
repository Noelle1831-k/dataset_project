"use strict";

function createJournal() {
  const entries = new Map();
  return {
    entries,
    record(trackId, bar, oldValue) {
      if (!entries.has(trackId)) entries.set(trackId, []);
      entries.get(trackId).push({ bar, oldValue });
    },
    hasUndo(trackId) {
      const bucket = entries.get(trackId);
      return bucket !== undefined && bucket.length > 0;
    },
    pop(trackId) {
      const bucket = entries.get(trackId);
      if (bucket === undefined || bucket.length === 0) return undefined;
      return bucket.pop();
    },
    clear(trackId) {
      entries.delete(trackId);
    },
  };
}

module.exports = { createJournal };
