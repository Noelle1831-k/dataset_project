"use strict";

// Indexed experiment repository and aggregate counters.

function createRegistry() {
  let items = new Map();

  function contains(ident) {
    return items.has(ident);
  }

  function add(reaction) {
    if (items.has(reaction.ident)) {
      return false;
    }
    items.set(reaction.ident, reaction);
    return true;
  }

  function get(ident) {
    return items.get(ident);
  }

  function remove(ident) {
    const found = items.get(ident);
    items.delete(ident);
    return found;
  }

  function all() {
    return Array.from(items.values());
  }

  function count() {
    return items.size;
  }

  function totalRuns() {
    let total = 0;
    for (const item of items.values()) {
      total += item.runs;
    }
    return total;
  }

  function clone() {
    const copy = new Map();
    for (const [ident, item] of items.entries()) {
      copy.set(ident, Object.assign({}, item));
    }
    return copy;
  }

  function restore(state) {
    const next = new Map();
    for (const [ident, item] of state.entries()) {
      next.set(ident, Object.assign({}, item));
    }
    items = next;
  }

  return { contains, add, get, remove, all, count, totalRuns, clone, restore };
}

module.exports = { createRegistry };
