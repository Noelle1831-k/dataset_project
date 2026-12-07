"use strict";
const { MAX_HISTORY, cloneTerritory } = require("./domain");
function createJournal() {
  const snapshots = [];
  return {
    push(items, round) {
      snapshots.push({ round, items: items.map(cloneTerritory) });
      if (snapshots.length > MAX_HISTORY) snapshots.shift();
    },
    size: () => snapshots.length,
    rollback(steps) {
      if (steps < 1 || steps >= snapshots.length) return undefined;
      const index = snapshots.length - 1 - steps;
      const target = snapshots[index];
      const restored = { round: target.round, items: target.items.map(cloneTerritory) };
      snapshots.splice(index + 1);
      return restored;
    },
  };
}
module.exports = { createJournal };
