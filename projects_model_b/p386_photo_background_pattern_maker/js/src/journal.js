"use strict";

function createJournal(capacity = 2500) {
  const stack = [];

  function record(registry) {
    stack.push(registry.snapshot());
    if (stack.length > capacity) {
      stack.shift();
    }
  }

  function depth() {
    return stack.length;
  }

  function rollback(registry, steps) {
    if (stack.length === 0) {
      return -1;
    }
    let applied = 0;
    while (applied < steps && stack.length > 0) {
      const snap = stack.pop();
      registry.restore(snap);
      applied += 1;
    }
    return applied;
  }

  return { record, depth, rollback };
}

module.exports = { createJournal };
