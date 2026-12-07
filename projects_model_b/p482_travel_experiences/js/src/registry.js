"use strict";

function createRegistry() {
  // Insertion-ordered id -> entity map with lookup and rollup helpers.
  const items = new Map();
  let registrations = 0;
  let removals = 0;

  function add(exp) {
    items.set(exp.ident, exp);
    registrations += 1;
    return exp;
  }

  function get(ident) {
    const exp = items.get(ident);
    return exp === undefined ? null : exp;
  }

  function has(ident) {
    return items.has(ident);
  }

  function remove(ident) {
    const exp = items.get(ident);
    if (exp === undefined) {
      return null;
    }
    items.delete(ident);
    removals += 1;
    return exp;
  }

  function entries() {
    return Array.from(items.values());
  }

  function size() {
    return items.size;
  }

  function totalSlots() {
    let total = 0;
    for (const exp of items.values()) {
      total += exp.slots;
    }
    return total;
  }

  function totalCost() {
    let total = 0;
    for (const exp of items.values()) {
      total += exp.cost;
    }
    return total;
  }

  function totalRevenue() {
    let total = 0;
    for (const exp of items.values()) {
      total += exp.revenue;
    }
    return total;
  }

  function counters() {
    return { registrations, removals };
  }

  return { add, get, has, remove, entries, size, totalSlots, totalCost, totalRevenue, counters };
}

module.exports = { createRegistry };
