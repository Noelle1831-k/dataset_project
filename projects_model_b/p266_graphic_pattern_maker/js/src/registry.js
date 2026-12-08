"use strict";

function pidOrder(left, right) {
  if (left.pid < right.pid) return -1;
  if (left.pid > right.pid) return 1;
  return 0;
}

function createRegistry() {
  const items = new Map();
  return {
    count: () => items.size,
    has: (pid) => items.has(pid),
    get: (pid) => items.get(pid),
    add: (pattern) => { items.set(pattern.pid, pattern); },
    remove: (pid) => { items.delete(pid); },
    replace: (pattern) => { items.set(pattern.pid, pattern); },
    all: () => Array.from(items.values()).sort(pidOrder),
    snapshot: () => {
      const copy = new Map();
      for (const [key, value] of items) copy.set(key, Object.assign({}, value));
      return copy;
    },
    restore: (snapshot) => {
      items.clear();
      for (const [key, value] of snapshot) items.set(key, Object.assign({}, value));
    },
  };
}

module.exports = { createRegistry };
