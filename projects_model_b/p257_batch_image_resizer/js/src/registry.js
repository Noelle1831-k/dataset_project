"use strict";

const { recordToState, recordFromState } = require("./domain");

function createRegistry() {
  const items = new Map();
  let mutationCount = 0;

  function get(ident) {
    return items.get(ident);
  }

  function add(record) {
    if (items.has(record.ident)) {
      return false;
    }
    items.set(record.ident, record);
    mutationCount += 1;
    return true;
  }

  function remove(ident) {
    if (!items.has(ident)) {
      return false;
    }
    items.delete(ident);
    mutationCount += 1;
    return true;
  }

  function values() {
    return Array.from(items.values());
  }

  function count() {
    return items.size;
  }

  function resizedCount() {
    let total = 0;
    for (const record of items.values()) {
      if (record.resized) {
        total += 1;
      }
    }
    return total;
  }

  function snapshot() {
    return values().map((record) => recordToState(record));
  }

  function restore(states) {
    items.clear();
    for (const state of states) {
      const record = recordFromState(state);
      items.set(record.ident, record);
    }
    mutationCount += 1;
  }

  return { get, add, remove, values, count, resizedCount, snapshot, restore };
}

module.exports = { createRegistry };
