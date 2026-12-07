'use strict';
// Bounded snapshot journal: append after each mutation, replay on rollback.
const MAX_DEPTH = 256;

function createJournal() {
  const records = [];
  return {
    depth: () => records.length,
    push: (snap) => {
      records.push(snap);
      if (records.length > MAX_DEPTH) {
        records.shift();
      }
    },
    rewind: (steps) => {
      if (steps < 1 || steps > records.length) {
        return { ok: false, snap: null };
      }
      const keep = records.length - steps;
      const snap = keep > 0 ? records[keep - 1] : new Map();
      records.splice(keep, records.length - keep);
      return { ok: true, snap: snap };
    }
  };
}

module.exports = { createJournal, MAX_DEPTH };
