"use strict";

function createRegistry() {
  const items = new Map();

  function add(sample) {
    if (items.has(sample.ident)) {
      return false;
    }
    items.set(sample.ident, sample);
    return true;
  }

  function update(sample) {
    if (!items.has(sample.ident)) {
      return false;
    }
    items.set(sample.ident, sample);
    return true;
  }

  function remove(ident) {
    if (!items.has(ident)) {
      return false;
    }
    items.delete(ident);
    return true;
  }

  function get(ident) {
    return items.get(ident);
  }

  function count() {
    return items.size;
  }

  function allSamples() {
    return Array.from(items.keys()).sort().map((key) => items.get(key));
  }

  function snapshot() {
    return new Map(items);
  }

  function restore(saved) {
    items.clear();
    for (const [key, value] of saved) {
      items.set(key, value);
    }
  }

  return { add, update, remove, get, count, allSamples, snapshot, restore };
}

module.exports = { createRegistry };
