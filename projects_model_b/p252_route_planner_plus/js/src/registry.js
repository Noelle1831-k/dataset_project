"use strict";
// Insertion-ordered route repository exposed through a closure factory.

function createRegistry() {
  const items = new Map();

  function has(rid) {
    return items.has(rid);
  }

  function get(rid) {
    return items.has(rid) ? items.get(rid) : undefined;
  }

  function put(route) {
    items.set(route.rid, route);
  }

  function remove(rid) {
    if (!items.has(rid)) {
      return false;
    }
    items.delete(rid);
    return true;
  }

  function routes() {
    return Array.from(items.values());
  }

  function count() {
    return items.size;
  }

  function modeCounts() {
    const counts = { WALK: 0, BUS: 0, CAR: 0 };
    for (const route of items.values()) {
      counts[route.mode] += 1;
    }
    return counts;
  }

  return { has, get, put, remove, routes, count, modeCounts };
}

module.exports = { createRegistry };
