"use strict";

const { ROLE_ORDER, cloneEntry } = require("./domain");

// A closure-backed identifier index with deterministic snapshots.
function createRegistry() {
  const items = new Map();
  let lookups = 0;

  function get(id) {
    lookups += 1;
    const found = items.get(id);
    return found === undefined ? undefined : cloneEntry(found);
  }

  function add(entry) {
    if (items.has(entry.id)) {
      return false;
    }
    items.set(entry.id, cloneEntry(entry));
    return true;
  }

  function remove(id) {
    const found = items.get(id);
    if (found === undefined) {
      return undefined;
    }
    items.delete(id);
    return cloneEntry(found);
  }

  function replace(entry) {
    if (!items.has(entry.id)) {
      return false;
    }
    items.set(entry.id, cloneEntry(entry));
    return true;
  }

  function allItems() {
    const result = [];
    for (const entry of items.values()) {
      result.push(cloneEntry(entry));
    }
    result.sort((left, right) => {
      if (left.id < right.id) {
        return -1;
      }
      return left.id > right.id ? 1 : 0;
    });
    return result;
  }

  function count() {
    return items.size;
  }

  function roleCounts() {
    const counts = {};
    for (const role of ROLE_ORDER) {
      counts[role] = 0;
    }
    for (const entry of items.values()) {
      counts[entry.role] = (counts[entry.role] || 0) + 1;
    }
    return counts;
  }

  function snapshot() {
    return allItems();
  }

  function restore(entries) {
    items.clear();
    for (const entry of entries) {
      items.set(entry.id, cloneEntry(entry));
    }
  }

  return {
    get, add, remove, replace, allItems, count,
    roleCounts, snapshot, restore,
    lookupCount: () => lookups,
  };
}

module.exports = { createRegistry };
