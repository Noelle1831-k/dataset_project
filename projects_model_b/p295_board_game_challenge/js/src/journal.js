"use strict";

function createJournal() {
  const history = new Map();
  const depths = new Map();
  return {
    record(cid, snapshot) {
      if (!history.has(cid)) history.set(cid, []);
      history.get(cid).push({ ...snapshot });
      depths.set(cid, (depths.get(cid) || 0) + 1);
    },
    rollback(cid) {
      const entries = history.get(cid) || [];
      if (entries.length === 0) return undefined;
      const snapshot = entries.pop();
      depths.set(cid, entries.length);
      return snapshot;
    },
    depth(cid) {
      return depths.get(cid) || 0;
    },
    hasHistory(cid) {
      return (history.get(cid) || []).length > 0;
    },
    discard(cid) {
      history.delete(cid);
      depths.delete(cid);
    },
  };
}

module.exports = { createJournal };
