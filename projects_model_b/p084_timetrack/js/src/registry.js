"use strict";

function createRegistry() {
  const items = new Map();

  function find(ident) {
    return items.get(ident);
  }

  function insert(activity) {
    items.set(activity.ident, activity);
  }

  function replaceMinutes(ident, minutes) {
    const current = items.get(ident);
    const updated = { ident: current.ident, category: current.category, minutes };
    items.set(ident, updated);
    return updated;
  }

  function remove(ident) {
    const current = items.get(ident);
    items.delete(ident);
    return current;
  }

  function entries() {
    return Array.from(items.values());
  }

  function activeCount() {
    return items.size;
  }

  function totalMinutes() {
    let total = 0;
    for (const activity of items.values()) {
      total += activity.minutes;
    }
    return total;
  }

  function snapshot() {
    return Array.from(items.values());
  }

  function restore(snapshot) {
    items.clear();
    for (const activity of snapshot) {
      items.set(activity.ident, activity);
    }
  }

  return {
    find,
    insert,
    replaceMinutes,
    remove,
    entries,
    activeCount,
    totalMinutes,
    snapshot,
    restore,
  };
}

module.exports = { createRegistry };
