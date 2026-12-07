"use strict";
const { MAX_ITEMS } = require("./domain");

function createRegistry() {
  const items = new Map();
  return {
    items,
    find(id) {
      return items.get(id);
    },
    add(photo) {
      if (items.size >= MAX_ITEMS || items.has(photo.id)) return false;
      items.set(photo.id, photo);
      return true;
    },
    remove(id) {
      return items.delete(id);
    },
    count() {
      return items.size;
    },
    placedCount() {
      let total = 0;
      for (const photo of items.values()) {
        if (photo.placed) total += 1;
      }
      return total;
    },
    ordered() {
      return [...items.values()].sort((a, b) => (a.id < b.id ? -1 : a.id > b.id ? 1 : 0));
    },
    clone() {
      const copy = createRegistry();
      for (const [id, photo] of items) copy.items.set(id, { ...photo });
      return copy;
    },
  };
}

module.exports = { createRegistry };
