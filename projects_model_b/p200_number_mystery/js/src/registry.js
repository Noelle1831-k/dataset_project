"use strict";

const { createEntry } = require("./domain");

const MAX_ENTRIES = 256;

function createRegistry() {
  const items = [];
  const index = new Map();
  let nextId = 1;

  function clear() {
    items.length = 0;
    index.clear();
    nextId = 1;
  }

  function add(value) {
    if (items.length >= MAX_ENTRIES) {
      return null;
    }
    const entity = createEntry(nextId, value);
    if (entity === null) {
      return null;
    }
    index.set(entity.ident, items.length);
    items.push(entity);
    nextId += 1;
    return entity;
  }

  function find(ident) {
    const position = index.get(ident);
    return position === undefined ? null : items[position];
  }

  function count() {
    return items.length;
  }

  function total() {
    let sum = 0;
    for (const entry of items) {
      sum += entry.value;
    }
    return sum;
  }

  function valueCount(wanted) {
    let matched = 0;
    for (const entry of items) {
      if (entry.value === wanted) {
        matched += 1;
      }
    }
    return matched;
  }

  function snapshot() {
    return {
      entries: items.map((entry) => [entry.ident, entry.value]),
      nextId,
    };
  }

  function restore(snapshot) {
    clear();
    for (const [ident, value] of snapshot.entries) {
      const entity = createEntry(ident, value);
      if (entity !== null) {
        index.set(entity.ident, items.length);
        items.push(entity);
      }
    }
    nextId = snapshot.nextId;
  }

  function values() {
    return items.map((entry) => entry.value);
  }

  return {
    items, index, clear, add, find, count, total, valueCount, snapshot, restore, values,
    getNextId: () => nextId,
  };
}

module.exports = { createRegistry, MAX_ENTRIES };
