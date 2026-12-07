"use strict";
const { MAX_TERRITORIES, cloneTerritory } = require("./domain");
function createRegistry() {
  const items = [];
  const index = Object.create(null);
  return {
    all: () => items,
    count: () => items.length,
    get: (tid) => (Object.prototype.hasOwnProperty.call(index, tid) ? index[tid] : undefined),
    has: (tid) => Object.prototype.hasOwnProperty.call(index, tid),
    add(item) {
      if (items.length >= MAX_TERRITORIES) return false;
      items.push(item);
      index[item.tid] = item;
      return true;
    },
    remove(tid) {
      if (!Object.prototype.hasOwnProperty.call(index, tid)) return false;
      const item = index[tid];
      delete index[tid];
      items.splice(items.indexOf(item), 1);
      return true;
    },
    clear() { items.length = 0; Object.keys(index).forEach((key) => delete index[key]); },
    snapshot: () => items.map(cloneTerritory),
  };
}
module.exports = { createRegistry };
