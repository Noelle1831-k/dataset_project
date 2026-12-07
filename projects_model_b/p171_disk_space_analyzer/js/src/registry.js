"use strict";

const MAX_ENTRIES = 2048;

function createRegistry() {
  const items = new Map();

  function put(entry) {
    if (!items.has(entry.path) && items.size >= MAX_ENTRIES) {
      return false;
    }
    items.set(entry.path, entry);
    return true;
  }

  function get(path) {
    return items.get(path);
  }

  function remove(path) {
    return items.delete(path);
  }

  function entries() {
    return Array.from(items.values());
  }

  function count() {
    return items.size;
  }

  function total() {
    let sum = 0;
    for (const entry of items.values()) {
      sum += entry.size;
    }
    return sum;
  }

  return { put, get, remove, entries, count, total };
}

module.exports = { MAX_ENTRIES, createRegistry };
