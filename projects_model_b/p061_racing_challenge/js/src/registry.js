"use strict";

const { cloneRacer, isActive } = require("./domain");

function createRegistry() {
  // A Map preserves insertion order while providing direct identifier lookups.
  const items = new Map();

  function add(racer) {
    items.set(racer.racerId, racer);
  }

  function get(racerId) {
    return items.get(racerId);
  }

  function has(racerId) {
    return items.has(racerId);
  }

  function remove(racerId) {
    const racer = items.get(racerId);
    items.delete(racerId);
    return racer;
  }

  function values() {
    return Array.from(items.values());
  }

  function count() {
    return items.size;
  }

  function activeCount() {
    let total = 0;
    for (const racer of items.values()) {
      if (isActive(racer)) {
        total += 1;
      }
    }
    return total;
  }

  function finishedCount() {
    let total = 0;
    for (const racer of items.values()) {
      if (racer.status === "finished") {
        total += 1;
      }
    }
    return total;
  }

  function snapshot() {
    const copied = [];
    for (const racer of items.values()) {
      copied.push(cloneRacer(racer));
    }
    return copied;
  }

  function replace(racers) {
    items.clear();
    for (const racer of racers) {
      items.set(racer.racerId, racer);
    }
  }

  return {
    add,
    get,
    has,
    remove,
    values,
    count,
    activeCount,
    finishedCount,
    snapshot,
    replace,
  };
}

module.exports = { createRegistry };
