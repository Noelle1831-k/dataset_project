"use strict";

function createRegistry() {
  const items = new Map();
  let addCount = 0;
  let updateCount = 0;
  let removeCount = 0;

  return {
    has(cid) {
      return items.has(cid);
    },
    add(clip) {
      items.set(clip.id, { ...clip });
      addCount += 1;
    },
    get(cid) {
      return items.get(cid);
    },
    replace(clip) {
      items.set(clip.id, { ...clip });
      updateCount += 1;
    },
    drop(cid) {
      if (!items.delete(cid)) return false;
      removeCount += 1;
      return true;
    },
    all() {
      return Array.from(items.values(), (clip) => ({ ...clip }));
    },
    snapshot() {
      return Array.from(items.values(), (clip) => ({ ...clip }));
    },
    restore(snapshot) {
      items.clear();
      for (const clip of snapshot) items.set(clip.id, { ...clip });
    },
    size() {
      return items.size;
    },
  };
}

module.exports = { createRegistry };
