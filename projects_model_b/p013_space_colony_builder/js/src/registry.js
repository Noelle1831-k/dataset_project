"use strict";
// Map-backed colony repository with identifier lookups.

function createRegistry() {
  const items = new Map();

  function count() {
    return items.size;
  }

  function has(id) {
    return items.has(id);
  }

  function add(colony) {
    items.set(colony.id, colony);
  }

  function find(id) {
    if (!has(id)) {
      return undefined;
    }
    return items.get(id);
  }

  function replace(colony) {
    items.set(colony.id, colony);
  }

  function allItems() {
    return Array.from(items.values());
  }

  function identifiers() {
    return Array.from(items.keys()).sort();
  }

  return { count, has, add, find, replace, allItems, identifiers };
}

module.exports = { createRegistry };
