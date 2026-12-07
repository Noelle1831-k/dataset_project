"use strict";

function createJournal() {
  const states = [];
  return {
    commit(registry) {
      states.push(registry.clone());
    },
    depth() {
      return Math.max(0, states.length - 1);
    },
    checkpointCount() {
      return states.length;
    },
    rollback(registry, steps) {
      if (!Number.isInteger(steps) || steps < 1) return null;
      if (states.length === 0 || steps > this.depth()) return null;
      const target = states.length - 1 - steps;
      const restored = states[target].clone();
      registry.items.clear();
      for (const [id, photo] of restored.items) registry.items.set(id, photo);
      states.length = target + 1;
      return target;
    },
  };
}

module.exports = { createJournal };
