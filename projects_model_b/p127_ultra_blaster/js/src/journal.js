/* Transaction snapshots and rollback replay exposed as a factory. */
"use strict";

const { cloneEnemies } = require("./domain");

function createJournal() {
  const snapshots = [];

  function clear() {
    snapshots.length = 0;
  }

  function depth() {
    return snapshots.length;
  }

  function record(world, enemies) {
    snapshots.push({
      world: { ...world },
      enemies: cloneEnemies(enemies),
    });
  }

  function rollback(count) {
    if (count < 1 || count > snapshots.length) {
      return null;
    }
    let chosen = null;
    for (let i = 0; i < count; i += 1) {
      chosen = snapshots.pop();
    }
    return {
      world: { ...chosen.world },
      enemies: cloneEnemies(chosen.enemies),
    };
  }

  return { clear, depth, record, rollback };
}

module.exports = { createJournal };
