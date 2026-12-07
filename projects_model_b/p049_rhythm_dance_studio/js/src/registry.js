'use strict';
// Indexed entity repository plus detached snapshot helpers.
function createRegistry() {
  const items = new Map();
  return {
    count: () => items.size,
    contains: (cid) => items.has(cid),
    get: (cid) => items.get(cid),
    insert: (item) => {
      if (items.has(item.cid)) {
        return false;
      }
      items.set(item.cid, item);
      return true;
    },
    remove: (cid) => {
      if (!items.has(cid)) {
        return null;
      }
      const item = items.get(cid);
      items.delete(cid);
      return item;
    },
    ordered: () => Array.from(items.keys()).sort().map((key) => items.get(key)),
    snapshot: () => {
      const snap = new Map();
      items.forEach((value, key) => snap.set(key, value.clone()));
      return snap;
    },
    restore: (snap) => {
      items.clear();
      snap.forEach((value, key) => items.set(key, value.clone()));
    }
  };
}

module.exports = { createRegistry };
