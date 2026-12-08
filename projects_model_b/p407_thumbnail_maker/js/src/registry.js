"use strict";

const { cloneEntity } = require("./domain");

const MAX_ENTITIES = 256;

function createRegistry() {
  const items = new Map();

  function count() {
    return items.size;
  }

  function readyCount() {
    let total = 0;
    for (const item of items.values()) {
      if (item.state === "READY") {
        total += 1;
      }
    }
    return total;
  }

  function get(ident) {
    return items.get(ident);
  }

  function has(ident) {
    return items.has(ident);
  }

  function add(entity) {
    if (items.has(entity.ident) || items.size >= MAX_ENTITIES) {
      return false;
    }
    items.set(entity.ident, entity);
    return true;
  }

  function remove(ident) {
    const found = items.get(ident);
    if (found !== undefined) {
      items.delete(ident);
    }
    return found;
  }

  function ordered() {
    return Array.from(items.keys()).sort().map((key) => items.get(key));
  }

  function snapshot() {
    return ordered().map((item) => cloneEntity(item));
  }

  function restore(snapshotItems) {
    items.clear();
    for (const item of snapshotItems) {
      items.set(item.ident, cloneEntity(item));
    }
  }

  return { count, readyCount, get, has, add, remove, ordered, snapshot, restore };
}

module.exports = { MAX_ENTITIES, createRegistry };
