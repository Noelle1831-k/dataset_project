"use strict";

const { cloneArchive, effectiveMb } = require("./domain");

function createRegistry() {
  const items = new Map();

  function add(archive) {
    items.set(archive.ident, archive);
  }

  function get(ident) {
    return items.get(ident);
  }

  function has(ident) {
    return items.has(ident);
  }

  function remove(ident) {
    const found = items.get(ident);
    if (found === undefined) {
      return undefined;
    }
    items.delete(ident);
    return found;
  }

  function count() {
    return items.size;
  }

  function ids() {
    return Array.from(items.keys()).sort();
  }

  function allItems() {
    return ids().map((key) => items.get(key));
  }

  function totalSize() {
    let total = 0;
    for (const archive of items.values()) {
      total += archive.size;
    }
    return total;
  }

  function totalUnits() {
    let total = 0;
    for (const archive of items.values()) {
      total += effectiveMb(archive);
    }
    return total;
  }

  function snapshot() {
    const copy = {};
    for (const [key, archive] of items.entries()) {
      copy[key] = cloneArchive(archive);
    }
    return copy;
  }

  function load(state) {
    items.clear();
    for (const key of Object.keys(state)) {
      items.set(key, cloneArchive(state[key]));
    }
  }

  return {
    add,
    get,
    has,
    remove,
    count,
    ids,
    allItems,
    totalSize,
    totalUnits,
    snapshot,
    load,
  };
}

module.exports = { createRegistry };
