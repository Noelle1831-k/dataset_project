"use strict";

const { MAX_RACERS, copyRacer } = require("./domain");

function createRegistry() {
  const items = new Map();

  function clear() {
    items.clear();
  }

  function add(racer) {
    if (items.size >= MAX_RACERS) {
      return false;
    }
    if (items.has(racer.ident)) {
      return false;
    }
    items.set(racer.ident, racer);
    return true;
  }

  function get(ident) {
    return items.get(ident);
  }

  function remove(ident) {
    return items.delete(ident);
  }

  function count() {
    return items.size;
  }

  function racers() {
    const keys = Array.from(items.keys()).sort();
    return keys.map((key) => items.get(key));
  }

  function snapshot() {
    return racers().map((racer) => copyRacer(racer));
  }

  function restore(snapshot) {
    items.clear();
    for (const racer of snapshot) {
      items.set(racer.ident, copyRacer(racer));
    }
  }

  return { clear, add, get, remove, count, racers, snapshot, restore };
}

module.exports = { createRegistry };
