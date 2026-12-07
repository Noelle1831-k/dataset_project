'use strict';

const { cloneLoop } = require('./domain');

/** Create an indexed loop repository backed by a Map. */
function createRegistry() {
  const loops = new Map();
  return {
    add(loop) {
      if (loops.has(loop.id)) return { ok: false, error: 'DUPLICATE' };
      loops.set(loop.id, loop);
      return { ok: true };
    },
    get(identifier) {
      return loops.get(identifier);
    },
    all() {
      return Array.from(loops.values()).sort((left, right) => {
        if (left.id < right.id) return -1;
        if (left.id > right.id) return 1;
        return 0;
      });
    },
    count() {
      return loops.size;
    },
    snapshot() {
      return Array.from(loops.values()).map(cloneLoop);
    },
    restore(snapshot) {
      loops.clear();
      for (const loop of snapshot) loops.set(loop.id, cloneLoop(loop));
    },
  };
}

module.exports = { createRegistry };
