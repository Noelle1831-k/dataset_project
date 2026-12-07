"use strict";

function createRegistry() {
  const items = new Map();

  function insert(record) {
    if (items.has(record.ident)) {
      return false;
    }
    items.set(record.ident, record);
    return true;
  }

  function put(record) {
    items.set(record.ident, record);
  }

  function find(ident) {
    return items.get(ident);
  }

  function discard(ident) {
    return items.delete(ident);
  }

  function values() {
    const ordered = Array.from(items.keys()).sort();
    return ordered.map((key) => items.get(key));
  }

  function count() {
    return items.size;
  }

  return { insert, put, find, discard, values, count };
}

function createCounters() {
  const totals = { registrations: 0, updates: 0, removals: 0 };
  return {
    note(command) {
      if (command === "REGISTER") totals.registrations += 1;
      if (command === "UPDATE") totals.updates += 1;
      if (command === "REMOVE") totals.removals += 1;
    },
    totals,
  };
}

module.exports = { createRegistry, createCounters };
