"use strict";

function byId(left, right) {
  if (left.id < right.id) return -1;
  return left.id > right.id ? 1 : 0;
}

function createRegistry() {
  const items = new Map();

  function add(entry) {
    if (items.has(entry.id)) return false;
    items.set(entry.id, entry);
    return true;
  }

  function replace(entry) {
    items.set(entry.id, entry);
  }

  function get(entryId) {
    return items.get(entryId);
  }

  function remove(entryId) {
    const entry = items.get(entryId);
    items.delete(entryId);
    return entry;
  }

  function all() {
    return Array.from(items.values()).sort(byId);
  }

  function size() {
    return items.size;
  }

  function categoryCount() {
    return new Set(all().map((entry) => entry.category)).size;
  }

  return { add, replace, get, remove, all, size, categoryCount };
}

module.exports = { createRegistry };
