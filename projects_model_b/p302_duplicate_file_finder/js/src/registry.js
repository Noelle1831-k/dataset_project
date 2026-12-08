"use strict";

function createRegistry() {
  let items = new Map();
  let addedTotal = 0;

  function contains(id) {
    return items.has(id);
  }

  function get(id) {
    return items.get(id);
  }

  function add(record) {
    items.set(record.id, record);
    addedTotal += 1;
    return record;
  }

  function replace(record) {
    items.set(record.id, record);
    return record;
  }

  function remove(id) {
    const record = items.get(id);
    items.delete(id);
    return record;
  }

  function activeRecords() {
    return [...items.keys()].sort().map((id) => items.get(id));
  }

  function totalBytes() {
    let total = 0;
    for (const record of items.values()) total += record.size;
    return total;
  }

  function snapshot() {
    return new Map(items);
  }

  function restore(snapshot) {
    items = new Map(snapshot);
  }

  return {
    contains, get, add, replace, remove, activeRecords, totalBytes, snapshot, restore,
    count: () => items.size,
    counters: () => ({ active: items.size, added: addedTotal }),
  };
}

module.exports = { createRegistry };
